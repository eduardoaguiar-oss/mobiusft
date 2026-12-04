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
#include <mobius/core/datetime/datetime.hpp>
#include <mobius/core/io/file.hpp>
#include <mobius/core/io/line_reader.hpp>
#include <mobius/core/kff/kff.hpp>
#include <mobius/core/log.hpp>
#include <mobius/core/string_view.hpp>
#include <mobius/core/string_functions.hpp>
#include <format>
#include <iostream>
#include <string>

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Show usage text
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
usage ()
{
    std::cerr << std::endl;
    std::cerr << "use: kff_merge_sizes path1 ...[pathN]" << std::endl;
    std::cerr << "e.g: kff_merge_sizes file1.kff file2.kff" << std::endl;

    // File format
    std::cerr << std::endl;
    std::cerr << "File format:" << std::endl;
    std::cerr << "\thash_type<TAB>hash_value<TAB>size" << std::endl;
    std::cerr << "e.g:" << std::endl;
    std::cerr << "\t1<TAB>5f4dcc3b5aa765d61d8327deb882cf99<TAB>123456" << std::endl;

    // Hash types
    std::cerr << std::endl;
    std::cout << "Hash types:" << std::endl;

    for (std::uint16_t i = 1; i < 32; i++)
    {
        auto desc = mobius::core::kff::get_hash_type_string (i);
        if (desc.empty ())
            break;
        else
            std::cout << '\t' << mobius::core::string::rpad (desc, 20) << std::endl;
    }

}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Log a message to standard error
// @param text The text to log
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
log (const std::string &text)
{
    std::cerr << mobius::core::datetime::now () << " " << text << std::endl;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Merge file sizes
// @param path The path to the size file
//
// @details The file should contain tab-separated values with the format:
//          hash_type<TAB>hash_value<TAB>size
// e.g:
//          1<TAB>5f4dcc3b5aa765d61d8327deb882cf99<TAB>123456
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
void
merge_file_sizes (const std::string &path)
{
    // Open file for reading
    auto f = mobius::core::io::new_file_by_path (path);
    auto fp = mobius::core::io::line_reader (f.new_reader ());

    // Start a new transaction for the import process
    auto db = mobius::core::kff::get_database ();
    auto transaction = db.new_transaction ();

    // process each line, setting file size for KFF entries
    log (std::format ("Processing file {}", f.get_name ()));
    std::string line;
    std::uint64_t count = 0;

    while (fp.read (line))
    {
        if (!line.empty () && line[0] != '#')
        {
            auto line_view = mobius::core::string_view::rstrip (line);
            auto data = mobius::core::string_view::split (line_view, "\t");

            if (data.size () == 3)
            {
                auto hash_type = mobius::core::string_view::to_integer (data[0]);
                auto hash_value = std::string (data[1]);
                auto size = mobius::core::string_view::to_integer (data[2]);

                // lookup
                auto kff_f = mobius::core::kff::lookup (hash_type, hash_value);

                if (kff_f && !kff_f.has_size ())
                {
                    kff_f.set_size (size);
                    ++count;
                }
            }
        }
    }

    // Commit the transaction to save all changes made during the import process
    log ("Committing transaction");
    transaction.commit ();

    log (std::format ("Sizes set: {}", count));
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Main function
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
int
main (int argc, char **argv)
{
    mobius::core::application app;
    app.start ();

    std::cerr << app.get_name () << " v" << app.get_version () << std::endl;
    std::cerr << app.get_copyright () << std::endl;
    std::cerr << "KFF Merge File Sizes v1.0" << std::endl;
    std::cerr << "by Eduardo Aguiar" << std::endl;

    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    // Parse command line
    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    int opt;

    while ((opt = getopt (argc, argv, "h")) != EOF)
    {
        switch (opt)
        {
            case 'h':
                usage ();
                exit (EXIT_SUCCESS);
                break;

            default:
                usage ();
                exit (EXIT_FAILURE);
        }
    }

    if (optind >= argc)
    {
        std::cerr << std::endl;
        std::cerr << "Error: You must enter at least one path" << std::endl;
        usage ();
        exit (EXIT_FAILURE);
    }

    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    // Merge file sizes
    // =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
    for (int i = optind; i < argc; ++i)
    {
        try
        {
            merge_file_sizes (argv[i]);
        }
        catch (const std::exception &e)
        {
            std::cerr << "Error: " << e.what () << std::endl;
            return EXIT_FAILURE;
        }
        catch (...)
        {
            std::cerr << "Unknown exception occurred" << std::endl;
            return EXIT_FAILURE;
        }
    }

    app.stop ();
    return EXIT_SUCCESS;
}
