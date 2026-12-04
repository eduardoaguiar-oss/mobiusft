// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// Mobius Forensic Toolkit
// Copyright (C) 2008-2026 Eduardo Aguiar
//
// This program is free software; you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the
// Free Software Foundation; either version 2, or (at your option) any later
// version.
//
// This program is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General
// Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include <mobius/core/application.hpp>
#include <mobius/core/database/database.hpp>
#include <mobius/core/database/db_execute_guard.hpp>
#include <mobius/core/decoder/hexstring.hpp>
#include <mobius/core/exception.inc>
#include <mobius/core/io/file.hpp>
#include <mobius/core/io/line_reader.hpp>
#include <mobius/core/kff/file.hpp>
#include <mobius/core/kff/kff.hpp>
#include <mobius/core/log.hpp>
#include <mobius/core/string_view.hpp>
#include <filesystem>
#include <format>
#include <mutex>
#include <ranges>
#include <stdexcept>
#include <algorithm>
#include <string>
#include <vector>

namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// Control variables
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

// @brief Schema version
static constexpr int SCHEMA_VERSION = 2;

// @brief Once flag for schema creation
static std::once_flag schema_once_;

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief File types
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static std::vector<std::string> FILE_TYPES = {
    "info",
    "ignored",
    "alert.csam",
    "alert.malware",
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Hash types
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static std::vector<std::string> HASH_TYPES = {
    "ed2k",
    "md5",
    "sha1",
    "sha2_256",
    "sha2_512",
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get and set the user version of the database schema
// @param db The database instance
// @param schema The schema name (default: "main")
// @return The user version, or 0 if not set
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static int
_get_user_version (mobius::core::database::database &db, const std::string &schema = "main")
{
    auto stmt = db.new_statement (std::format ("PRAGMA {}.user_version", schema));
    return stmt.fetch_row () ? static_cast<int> (stmt.get_column_int64 (0)) : 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Set the user version of the database schema
// @param db The database instance
// @param version The user version to set
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
_set_user_version (mobius::core::database::database &db, int version)
{
    db.execute (std::format ("PRAGMA main.user_version = {}", version));
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create DB tables
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
_create_tables (mobius::core::database::database &db)
{
    // Table: meta
    db.execute (
        "CREATE TABLE IF NOT EXISTS meta "
        "(key TEXT PRIMARY KEY, value BLOB);"
    );

    db.execute (
        "INSERT OR IGNORE INTO meta (key, value) VALUES "
        "('creation_time', datetime ('now')), "
        "('file_count', '0'), "
        "('hash_count', '0'), "
        "('alert_count', '0'), "
        "('thumbnail_count', '0');"
    );

    // Table: file
    db.execute (
        "CREATE TABLE IF NOT EXISTS files "
        "(id INTEGER PRIMARY KEY, type INTEGER NOT NULL, size INTEGER NULL);"
    );

    // Table: hash
    db.execute (
        "CREATE TABLE IF NOT EXISTS hashes "
        "(type INTEGER NOT NULL, value BLOB NOT NULL, file_id INTEGER NOT NULL, PRIMARY KEY (type, value)) WITHOUT "
        "ROWID;"
    );

    // Table: thumbnail
    db.execute (
        "CREATE TABLE IF NOT EXISTS thumbnails "
        "(file_id INTEGER PRIMARY KEY, data BLOB);"
    );

    // Table: attribute
    db.execute (
        "CREATE TABLE IF NOT EXISTS attributes "
        "(file_id INTEGER NOT NULL, type INTEGER NOT NULL, value BLOB, PRIMARY KEY (file_id, type));"
    );

    // Table: file_type
    db.execute (
        "CREATE TABLE IF NOT EXISTS file_types "
        "(id INTEGER PRIMARY KEY, name TEXT NOT NULL);"
    );

    db.execute (
        "INSERT OR REPLACE INTO file_types (id, name) VALUES "
        "(1, 'info'), "
        "(2, 'ignored'), "
        "(3, 'alert.csam'), "
        "(4, 'alert.malware');"
    );

    // Table: hash_type
    db.execute (
        "CREATE TABLE IF NOT EXISTS hash_types "
        "(id INTEGER PRIMARY KEY, name TEXT NOT NULL);"
    );

    db.execute (
        "INSERT OR REPLACE INTO hash_types (id, name) VALUES "
        "(1, 'ed2k'), "
        "(2, 'md5'), "
        "(3, 'sha1'), "
        "(4, 'sha2_256'), "
        "(5, 'sha2_512');"
    );

    // Table: attribute_type
    db.execute (
        "CREATE TABLE IF NOT EXISTS attribute_types "
        "(id INTEGER PRIMARY KEY, name TEXT NOT NULL);"
    );

    db.execute (
        "INSERT OR REPLACE INTO attribute_types (id, name) VALUES "
        "(1, 'password');"
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create DB indexes
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
_create_indexes (mobius::core::database::database &db)
{
    db.execute ("CREATE INDEX IF NOT EXISTS idx_file_size ON files (size);");
    db.execute ("CREATE UNIQUE INDEX IF NOT EXISTS idx_hash_file ON hashes (file_id, type);");
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Drop all KFF-related tables from the database
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
_drop_tables (mobius::core::database::database &db)
{
    db.execute ("DROP TABLE IF EXISTS main.meta;");
    db.execute ("DROP TABLE IF EXISTS main.files;");
    db.execute ("DROP TABLE IF EXISTS main.hashes;");
    db.execute ("DROP TABLE IF EXISTS main.attributes;");
    db.execute ("DROP TABLE IF EXISTS main.thumbnails;");
    db.execute ("DROP TABLE IF EXISTS main.file_types;");
    db.execute ("DROP TABLE IF EXISTS main.hash_types;");
    db.execute ("DROP TABLE IF EXISTS main.attribute_types;");
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create DB schema (tables and indexes)
// @param db The database instance
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
_ensure_schema (mobius::core::database::database &db)
{
    mobius::core::log log (__FILE__, __FUNCTION__);

    auto transaction = db.new_transaction ();
    int version = _get_user_version (db);

    if (version == 0)
    {
        _create_tables (db);
        _create_indexes (db);
        _set_user_version (db, SCHEMA_VERSION);
    }

    else if (version != SCHEMA_VERSION)
    {
        log.warning (__LINE__, "KFF database has an incompatible schema. Please populate it again");
        _create_tables (db);
        _create_indexes (db);
    }

    transaction.commit ();
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Update meta counters for files, hashes, and alerts
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
_update_counters (mobius::core::database::database &db)
{
    db.execute (
        std::format (
            "INSERT OR REPLACE INTO meta (key, value) VALUES "
            "('file_count',      (SELECT COUNT(*) FROM main.files)), "
            "('hash_count',      (SELECT COUNT(*) FROM main.hashes)), "
            "('alert_count',     (SELECT COUNT(*) FROM main.files WHERE type >= {})), "
            "('thumbnail_count', (SELECT COUNT(*) FROM main.thumbnails));",
            mobius::core::kff::FILE_TYPE_ALERT
        )
    );
}

} // namespace

namespace mobius::core::kff
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// File generator implementation
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class file_generator_impl : public mobius::core::generator_impl_base<file>
{
  public:
    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    // @brief Constructor
    // @param stmt Database statement to fetch files from
    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    explicit file_generator_impl (const mobius::core::database::statement &stmt)
        : stmt_ (stmt)
    {
    }

    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    // @brief Fetch next file from the database
    // @param f File object to populate
    // @return True if a file was fetched, false if no more files are available
    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    bool
    next (file &f) final
    {
        if (!stmt_.fetch_row ())
            return false;

        f = file (
            stmt_.get_column_int64 (0),
            static_cast<int> (stmt_.get_column_int64 (1)),
            stmt_.is_column_null (2) ? -1 : stmt_.get_column_int64 (2)
        );

        return true;
    }

  private:
    mobius::core::database::statement stmt_;
};

static_assert (std::ranges::input_range<mobius::core::generator<file>>);

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get database instance
// @return Database object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::database::database
get_database ()
{
    thread_local mobius::core::database::database db;

    if (!db)
    {
        mobius::core::application app;
        mobius::core::database::database new_db (app.get_config_path ("kff.db"));

        new_db.execute ("PRAGMA busy_timeout = 60000");
        new_db.execute ("PRAGMA journal_mode = WAL");
        new_db.execute ("PRAGMA synchronous = NORMAL");

        std::call_once (schema_once_, _ensure_schema, std::ref (new_db));
        db = new_db;
    }

    return db;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Clear KFF database
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
clear ()
{
    auto db = get_database ();

    _drop_tables (db);
    _create_tables (db);
    _create_indexes (db);
    _update_counters (db);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Finalize the KFF database and export it to the specified output path
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
finalize ()
{
    auto db = get_database ();

    _create_indexes (db);
    _update_counters (db);
    _set_user_version (db, SCHEMA_VERSION);

    db.execute ("PRAGMA analysis_limit = 1000;");
    db.execute ("ANALYZE main;");

    //db.execute ("PRAGMA wal_checkpoint (TRUNCATE);");
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new transaction to KFF database
// @return New database transaction
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::database::transaction
new_transaction ()
{
    auto db = get_database ();
    return db.new_transaction ();
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get next file ID
// @return Next file ID as int64_t
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::int64_t
get_next_file_id ()
{
    auto db = get_database ();

    auto stmt = db.new_statement ("SELECT COALESCE(MAX(id), 0) + 1 FROM files");
    stmt.fetch_row ();

    return stmt.get_column_int64 (0);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if file size exists in the database
// @param size The file size to check
// @return True if the size exists, false otherwise
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
has_size (std::uint64_t size)
{
    auto db = get_database ();

    auto stmt = db.new_statement ("SELECT 1 FROM files WHERE size = ? LIMIT 1");
    stmt.bind (1, static_cast<int64_t> (size));

    return stmt.fetch_row ();
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get file type index by name
// @param name The name of the file type
// @return The index of the file type, or an invalid index if not found
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::uint16_t
get_file_type (const std::string &name)
{
    auto iter = std::find (FILE_TYPES.begin (), FILE_TYPES.end (), name);

    if (iter != FILE_TYPES.end ())
        return static_cast<std::uint16_t> (std::distance (FILE_TYPES.begin (), iter)) + 1;

    return 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get file type by index
// @param index The index of the file type
// @return The file type as a string, or an empty string if the index is invalid
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::string
get_file_type_string (std::uint16_t index)
{
    if (index > 0 && index <= FILE_TYPES.size ())
        return FILE_TYPES[index - 1];

    return {};
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get hash type index by name
// @param name The name of the hash type
// @return The index of the hash type, or 0 if not found
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::uint16_t
get_hash_type (const std::string &name)
{
    auto iter = std::find (HASH_TYPES.begin (), HASH_TYPES.end (), name);

    if (iter != HASH_TYPES.end ())
        return static_cast<std::uint16_t> (std::distance (HASH_TYPES.begin (), iter)) + 1;

    return 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get hash type by index
// @param index The index of the hash type
// @return The hash type as a string, or an empty string if the index is invalid
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::string
get_hash_type_string (std::uint16_t index)
{
    if (index > 0 && index <= HASH_TYPES.size ())
        return HASH_TYPES[index - 1];

    return {};
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get total file count in the database
// @return Total number of files
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::uint64_t
get_file_count ()
{
    auto db = get_database ();
    auto stmt = db.new_statement ("SELECT value FROM meta WHERE key = 'file_count'");

    if (stmt.fetch_row ())
        return stmt.get_column_int64 (0);

    return 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get total hash count in the database
// @return Total number of hashes
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::uint64_t
get_hash_count ()
{
    auto db = get_database ();
    auto stmt = db.new_statement ("SELECT value FROM meta WHERE key = 'hash_count'");

    if (stmt.fetch_row ())
        return stmt.get_column_int64 (0);

    return 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get total alert count in the database
// @return Total number of alerts
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::uint64_t
get_alert_count ()
{
    auto db = get_database ();
    auto stmt = db.new_statement ("SELECT value FROM meta WHERE key = 'alert_count'");

    if (stmt.fetch_row ())
        return stmt.get_column_int64 (0);

    return 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get total thumbnail count in the database
// @return Total number of thumbnails
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
std::uint64_t
get_thumbnail_count ()
{
    auto db = get_database ();
    auto stmt = db.new_statement ("SELECT value FROM meta WHERE key = 'thumbnail_count'");

    if (stmt.fetch_row ())
        return stmt.get_column_int64 (0);

    return 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Lookup a file by its hash in the database
// @param hash_type The type of hash (e.g., HASH_TYPE_MD5, HASH_TYPE_SHA1)
// @param hash_value The hash value to look up
// @return File object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
file
lookup (std::uint16_t hash_type, const std::string &hash_value)
{
    auto db = get_database ();

    auto stmt = db.new_statement ("SELECT file_id FROM hashes WHERE type = ? AND value = ?");
    stmt.bind (1, hash_type);
    stmt.bind (2, mobius::core::decoder::hexstring (hash_value));

    if (stmt.fetch_row ())
    {
        auto file_id = stmt.get_column_int64 (0);
        return file (file_id);
    }

    return {};
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get file by ID
// @param id The ID of the file
// @return The file object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
file
get_file (std::int64_t id)
{
    mobius::core::kff::file f;

    auto db = get_database ();
    auto stmt = db.new_statement ("SELECT id, type, size FROM files WHERE id = ?");
    stmt.bind (1, id);

    if (stmt.fetch_row ())
    {
        auto id = stmt.get_column_int64 (0);
        auto type = stmt.get_column_int64 (1);
        auto size = stmt.is_column_null (2) ? -1 : stmt.get_column_int64 (2);

        f = file (id, type, size);
    }

    return f;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Insert a new file into the database
// @param db The database connection
// @param file_id The ID of the new file
// @param type The type of the new file
// @param size The size of the new file
// @return File object representing the newly inserted file
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
file
new_file (std::int64_t file_id, std::uint16_t type, std::int64_t size)
{
    thread_local mobius::core::database::statement stmt;

    if (!stmt)
    {
        auto db = mobius::core::kff::get_database ();

        stmt = db.new_statement (
            "INSERT INTO files (id, type, size) "
            "VALUES (?,?,?)"
        );
    }

    stmt.bind (1, file_id);
    stmt.bind (2, type);

    if (size == -1)
        stmt.bind_null (3);
    else
        stmt.bind (3, size);

    stmt.execute ();
    stmt.reset ();

    return file (file_id, type, size);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Iterate over all files
// @return A file_range object for iterating over all files
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::generator<file>
iter_files ()
{
    auto db = get_database ();
    auto stmt = db.new_statement ("SELECT id, type, size FROM files ORDER BY id");

    return mobius::core::generator<file> (std::make_shared<file_generator_impl> (stmt));
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Iterate over all files
// @param type The type of files to iterate over
// @return A file_range object for iterating over all files
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::generator<file>
iter_files_by_type (std::uint16_t type)
{
    auto db = get_database ();
    auto stmt = db.new_statement ("SELECT id, type, size FROM files WHERE type = ? ORDER BY id");
    stmt.bind (1, static_cast<std::int64_t> (type));

    return mobius::core::generator<file> (std::make_shared<file_generator_impl> (stmt));
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Export the current KFF database to a specified output file
// @param path Path to the output file
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
export_database (const std::string &path)
{
    mobius::core::log log (__FILE__, __FUNCTION__);

    auto f = mobius::core::io::new_file_by_path (path);

    if (f.exists ())
        f.remove ();

    try
    {
        auto db = get_database ();
        auto stmt = db.new_statement ("VACUUM INTO ?");
        stmt.bind (1, path);
        stmt.execute ();
    }
    catch (const std::exception &e)
    {
        log.error (__LINE__, std::string ("Error exporting database: ") + e.what ());

        if (f.exists ())
            f.remove ();

        throw;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Export thumbnails to a file
// @param path The path to the output file
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
export_thumbnails (const std::string &path)
{
    mobius::core::log log (__FILE__, __FUNCTION__);

    // Remove the output database file if it already exists
    auto f = mobius::core::io::new_file_by_path (path);

    if (f.exists ())
        f.remove ();

    // Export thumbnails to the specified output database file
    try
    {
        auto db = get_database ();
        mobius::core::database::db_execute_guard guard (db);

        // Attach the output database
        guard.attach (path, "out_db");

        // Set cache and memory mapping settings for the main and out_db databases to optimize performance
        guard.set_pragma ("main", "cache_size", "-1000000");
        guard.set_pragma ("main", "mmap_size", "4294967296");
        db.execute ("PRAGMA out_db.synchronous = OFF;");
        db.execute ("PRAGMA out_db.journal_mode = OFF;");

        // Begin a new transaction for exporting thumbnails
        auto transaction = db.new_transaction ();

        // Export thumbnails
        db.execute (
            "CREATE TABLE out_db.thumbnails AS "
            "SELECT h.type AS type, h.value AS value, t.data AS data "
            "FROM thumbnails t JOIN hashes h ON h.file_id = t.file_id "
            "ORDER BY h.type, h.value;"
        );

        // Commit the transaction to save the exported data
        transaction.commit ();
    }
    catch (const std::exception &e)
    {
        log.error (__LINE__, std::string ("Error exporting thumbnails: ") + e.what ());

        if (f.exists ())
            f.remove ();

        throw;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Merge thumbnails
// @param path Path to the input database from which to merge data
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
merge_thumbnails (const std::string &path)
{
    // Attach the input database
    auto db = get_database ();
    mobius::core::database::db_execute_guard guard (db);

    guard.attach (path, "in_db");

    // Set cache and memory mapping settings for the main and out_db databases to optimize performance
    guard.set_pragma ("main", "cache_size", "-1000000");
    guard.set_pragma ("main", "mmap_size", "4294967296");
    db.execute ("PRAGMA in_db.cache_size = -1000000;");
    db.execute ("PRAGMA in_db.mmap_size = 4294967296;");

    // Start a new transaction for the import process
    auto transaction = db.new_transaction ();

    // Merge thumbnails from the input database into the current database, avoiding conflicts on file_id
    db.execute (
        "INSERT INTO thumbnails (file_id, data) "
        "SELECT h.file_id, m.data "
        "FROM in_db.thumbnails m "
        "JOIN hashes h ON h.type = m.type AND h.value = m.value "
        "ORDER BY CASE m.type "
        "  WHEN 5 THEN 1 "
        "  WHEN 4 THEN 2 "
        "  WHEN 3 THEN 3 "
        "  WHEN 2 THEN 4 "
        "  WHEN 1 THEN 5 "
        "END "
        "ON CONFLICT (file_id) DO NOTHING;"
    );

    // Update meta table with the latest count for thumbnails
    db.execute (
        "INSERT OR REPLACE INTO meta (key, value) "
        "VALUES ('thumbnail_count', (SELECT COUNT (*) FROM main.thumbnails));"
    );

    // Commit the transaction to save the exported data
    transaction.commit ();
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Populate the KFF database from database file
// @param path The path to the database file
// @details This function reads the specified database file and populates the KFF database with the contained hash information.
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
populate_from_database (const std::string &path)
{
    mobius::core::log log (__FILE__, __FUNCTION__);
    log.info (__LINE__, std::format ("Populating KFF from database file at {}", path));

    auto db = get_database ();

    // Attach the source database for reading
    mobius::core::database::db_execute_guard guard (db);
    guard.attach (path, "src");

    if (_get_user_version (db, "src") != SCHEMA_VERSION)
        throw std::runtime_error (MOBIUS_EXCEPTION_MSG ("Not a KFF database of the current schema version"));

    // Start a new transaction for the import process
    auto transaction = db.new_transaction ();

    log.info (__LINE__, "Creating tables");
    _drop_tables (db);   // v1 and v2 names alike
    _create_tables (db); // tables only, indexes after loading

    // Import files table
    log.info (__LINE__, "Loading files table");
    db.execute (
        "INSERT INTO main.files (id, type, size) "
        "SELECT id, type, size FROM src.files ORDER BY id;"
    );

    // Import hashes table
    log.info (__LINE__, "Loading hashes table");
    db.execute (
        "INSERT INTO main.hashes (type, value, file_id) "
        "SELECT type, value, file_id FROM src.hashes ORDER BY type, value;"
    );

    // Import thumbnails table
    log.info (__LINE__, "Loading thumbnails table");
    db.execute (
        "INSERT INTO main.thumbnails (file_id, data) "
        "SELECT file_id, data FROM src.thumbnails ORDER BY file_id;"
    );

    // Import attributes table
    log.info (__LINE__, "Loading attribute table");
    db.execute (
        "INSERT INTO main.attributes (file_id, type, value) "
        "SELECT file_id, type, value FROM src.attributes ORDER BY file_id, type;"
    );

    log.info (__LINE__, "Executing finalize");
    finalize ();

    log.info (__LINE__, "Commiting changes");
    transaction.commit ();

    db.execute ("PRAGMA wal_checkpoint (TRUNCATE);");
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Populate the KFF database with IPED hashes
// @param path The path to the IPED database file
// @details This function imports hash information from an IPED database into the KFF database.
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
populate_from_iped_hashes (const std::string &path)
{
    mobius::core::log log (__FILE__, __FUNCTION__);
    log.info (__LINE__, std::format ("Populating KFF from IPED hashes file at {}", path));

    auto db = get_database ();
    mobius::core::database::db_execute_guard guard (db);
    guard.attach (path, "iped");
    guard.set_pragma ("main", "cache_size", "-2000000");

    auto transaction = db.new_transaction ();

    log.info (__LINE__, "Creating tables");
    _drop_tables (db);   // v1 and v2 names alike
    _create_tables (db); // tables only, indexes after loading

    log.info (__LINE__, "Loading files table");
    db.execute (
        std::format (
            "INSERT INTO main.files (id, type, size) "
            "SELECT hash_id, CASE value WHEN 'pedo' THEN {} WHEN 'known' THEN {} END, NULL "
            "  FROM iped.hashes_properties "
            " WHERE property_id = 12 AND value IN ('pedo', 'known') "
            " ORDER BY hash_id;",
            FILE_TYPE_ALERT_CSAM,
            FILE_TYPE_IGNORED
        )
    );

    log.info (__LINE__, "Updating file sizes");
    db.execute (
        "UPDATE main.files SET size = CAST (p.value AS INTEGER) "
        "  FROM iped.hashes_properties p "
        " WHERE p.property_id = 23 AND p.hash_id = files.id;"
    );

    log.info (__LINE__, "Loading hashes table");
    db.execute (
        std::format (
            "WITH src AS (SELECT h.* FROM iped.hashes h JOIN main.files f ON f.id = h.hash_id) "
            "INSERT INTO main.hashes (type, value, file_id) "
            "SELECT type, value, file_id FROM ( "
            "  SELECT {} AS type, md5 AS value, hash_id AS file_id FROM src UNION ALL "
            "  SELECT {}, edonkey, hash_id FROM src UNION ALL "
            "  SELECT {}, sha1,    hash_id FROM src UNION ALL "
            "  SELECT {}, sha256,  hash_id FROM src) "
            "WHERE value IS NOT NULL AND length (value) > 0 "
            "ORDER BY type, value "
            "ON CONFLICT (type, value) DO NOTHING;",
            HASH_TYPE_MD5,
            HASH_TYPE_ED2K,
            HASH_TYPE_SHA1,
            HASH_TYPE_SHA2_256
        )
    );

    log.info (__LINE__, "Executing finalize");
    finalize ();

    log.info (__LINE__, "Commiting changes");
    transaction.commit();

    db.execute ("PRAGMA wal_checkpoint (TRUNCATE);");
}

} // namespace mobius::core::kff
