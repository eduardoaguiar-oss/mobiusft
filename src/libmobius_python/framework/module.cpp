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

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief  C++ API mobius.framework module wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "module.hpp"
#include <pygil.hpp>
#include <pymobius.hpp>
#include "attribute.hpp"
#include "category.hpp"
#include "config.hpp"
#include "evidence_processor/module.hpp"
#include "model/module.hpp"

#include <pycallback.hpp>
#include <pyfunction.hpp>
#include "core/io/folder.hpp"
#include "core/io/reader.hpp"
#include "core/pod/data.hpp"

namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Module methods
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef module_methods[] = {
    {"get_categories", mobius::py::f_framework_get_categories, METH_NOARGS, "Get all categories"},
    {"get_category", mobius::py::f_framework_get_category, METH_O, "Get category"},
    {"get_config", mobius::py::f_framework_get_config, METH_O, "Get config value"},
    {"has_config", mobius::py::f_framework_has_config, METH_O, "Check if config values exists"},
    {"new_category", mobius::py::f_framework_new_category, METH_O, "Create new category"},
    {"new_category_transaction",
     mobius::py::f_framework_new_category_transaction,
     METH_NOARGS,
     "Create new transaction to category database"},
    {"set_config", mobius::py::f_framework_set_config, METH_VARARGS, "Set config value"},
    {"remove_categories", mobius::py::f_framework_remove_categories, METH_NOARGS, "Remove all categories"},
    {"remove_category", mobius::py::f_framework_remove_category, METH_O, "Remove category"},
    {"remove_config", mobius::py::f_framework_remove_config, METH_O, "Remove config value"},
    {nullptr, nullptr, 0, nullptr} // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Module definition structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyModuleDef module_def = {
    PyModuleDef_HEAD_INIT,
    "mobius.framework",
    "Mobius Forensic Toolkit mobius.framework module",
    -1,
    module_methods,
    nullptr,
    nullptr,
    nullptr,
    nullptr
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create module
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::py::pymodule
new_framework_module ()
{
    // Initialize module
    mobius::py::pymodule module (&module_def);

    // Add types
    module.add_type ("attribute", mobius::py::get_framework_attribute_type ());
    module.add_type ("category", mobius::py::get_framework_category_type ());

    // Add constants
    module.add_constant ("SCAN_TYPE_CANONICAL_FOLDERS", 1);
    module.add_constant ("SCAN_TYPE_ALL_FOLDERS", 2);
    module.add_constant ("SCAN_TYPE_ALL_FILES", 3);

    // Add submodules
    module.add_submodule ("evidence_processor", new_framework_evidence_processor_module ());
    module.add_submodule ("model", new_framework_model_module ());

    // Return module
    return module;
}

namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>sampling_file</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class sampling_file_callback
{
  public:
    sampling_file_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (const std::string &sampling_id, const mobius::core::io::reader &reader)
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (sampling_id), pymobius_core_io_reader_to_pyobject (reader));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<sampling_file_callback> cb_1_ ("sampling_file");

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>sampling_folder</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class sampling_folder_callback
{
  public:
    sampling_folder_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (const std::string &sampling_id, const mobius::core::io::folder &folder)
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (sampling_id), pymobius_core_io_folder_to_pyobject (folder));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<sampling_folder_callback> cb_2_ ("sampling_folder");

} // namespace
