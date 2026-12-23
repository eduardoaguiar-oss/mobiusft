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

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @file registry.cpp
// @brief C++ API <i>mobius.core.os.win.registry.registry</i> class wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "registry.hpp"
#include "registry_data.hpp"
#include "registry_value.hpp"
#include "registry_key.hpp"
#include "registry_file.hpp"
#include <core/io/reader.hpp>
#include <pycall.hpp>
#include <stdexcept>

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>files</i> Attribute getter
// @param self Object
// @return <i>files</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_files (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_os_win_registry_registry_o> (
        self, &mobius::core::os::win::registry::registry::get_files
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>keys</i> Attribute getter
// @param self Object
// @return <i>keys</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_keys (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_os_win_registry_registry_o> (
        self, &mobius::core::os::win::registry::registry::get_keys
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Getters and setters structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyGetSetDef tp_getset[] =
{
    {"files", tp_getter_files, nullptr, "registry files", nullptr},
    {"keys", tp_getter_keys, nullptr, "root keys", nullptr},
    {nullptr, nullptr, nullptr, nullptr, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_file_by_path</i> method implementation
// @param self Object
// @param args Argument list
// @return new registry file
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_file_by_path (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_role = mobius::py::get_arg<std::string> (args, 0);
        auto arg_path = mobius::py::get_arg<std::string> (args, 1);
        auto arg_localpath = mobius::py::get_arg<std::string> (args, 2);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::add_file_by_path, arg_role, arg_path, arg_localpath
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_file_by_reader</i> method implementation
// @param self Object
// @param args Argument list
// @return new registry file
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_file_by_reader (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_role = mobius::py::get_arg<std::string> (args, 0);
        auto arg_path = mobius::py::get_arg<std::string> (args, 1);
        auto arg_reader = mobius::py::get_arg<mobius::core::io::reader> (args, 2);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::add_file_by_reader, arg_role, arg_path, arg_reader
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_file_by_url</i> method implementation
// @param self Object
// @param args Argument list
// @return new registry file
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_file_by_url (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_role = mobius::py::get_arg<std::string> (args, 0);
        auto arg_path = mobius::py::get_arg<std::string> (args, 1);
        auto arg_url = mobius::py::get_arg<std::string> (args, 2);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::add_file_by_url, arg_role, arg_path, arg_url
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_data_by_mask</i> method implementation
// @param self Object
// @param arg Argument
// @return list of data
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_data_by_mask (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_mask = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::get_data_by_mask, arg_mask
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_data_by_path</i> method implementation
// @param self Object
// @param arg Argument
// @return None
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_data_by_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_path = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::get_data_by_path, arg_path
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_key_by_mask</i> method implementation
// @param self Object
// @param arg Argument
// @return list of keys
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_key_by_mask (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_mask = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::get_key_by_mask, arg_mask
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_key_by_path</i> method implementation
// @param self Object
// @param arg Argument
// @return None
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_key_by_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_path = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::get_key_by_path, arg_path
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_syskey</i> method implementation
// @param self Object
// @return Syskey
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_syskey (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_os_win_registry_registry_o> (
        self, &mobius::core::os::win::registry::registry::get_syskey
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_value_by_mask</i> method implementation
// @param self Object
// @param arg Argument
// @return list of values
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_value_by_mask (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_mask = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::get_value_by_mask, arg_mask
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_value_by_path</i> method implementation
// @param self Object
// @param arg Argument
// @return None
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_value_by_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_path = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::get_value_by_path, arg_path
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_file</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_file (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_uid = mobius::py::get_arg<std::uint32_t> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_o> (
            self, &mobius::core::os::win::registry::registry::remove_file, arg_uid
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Methods structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef tp_methods[] =
{
    {"add_file_by_path", tp_f_add_file_by_path, METH_VARARGS, "add_file_by_path(role,path,localpath)\n--\n\nadd registry file by local path"},
    {"add_file_by_reader", tp_f_add_file_by_reader, METH_VARARGS, "add_file_by_reader(role,path,reader)\n--\n\nadd registry file by reader"},
    {"add_file_by_url", tp_f_add_file_by_url, METH_VARARGS, "add_file_by_url(role,path,url)\n--\n\nadd registry file by URL"},
    {"get_data_by_mask", tp_f_get_data_by_mask, METH_O, "get_data_by_mask(mask)\n--\n\nget data by mask"},
    {"get_data_by_path", tp_f_get_data_by_path, METH_O, "get_data_by_path(path)\n--\n\nget data by path"},
    {"get_key_by_mask", tp_f_get_key_by_mask, METH_O, "get_key_by_mask(mask)\n--\n\nget keys by mask"},
    {"get_key_by_path", tp_f_get_key_by_path, METH_O, "get_key_by_path(path)\n--\n\nget key by path"},
    {"get_syskey", tp_f_get_syskey, METH_NOARGS, "get_syskey()\n--\n\nget syskey"},
    {"get_value_by_mask", tp_f_get_value_by_mask, METH_O, "get_value_by_mask(mask)\n--\n\nget values by mask"},
    {"get_value_by_path", tp_f_get_value_by_path, METH_O, "get_value_by_path(path)\n--\n\nget value by path"},
    {"remove_file", tp_f_remove_file, METH_O, "remove_file(uid)\n--\n\nremove registry file from registry"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>registry</i> Constructor
// @param type Type object
// @param args Argument list
// @param kwds Keywords dict
// @return new <i>registry</i> object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_new (PyTypeObject *type, PyObject *, PyObject *)
{
    core_os_win_registry_registry_o *ret = reinterpret_cast <core_os_win_registry_registry_o *> (type->tp_alloc (type, 0));

    if (ret)
    {
        try
        {
            ret->obj = new mobius::core::os::win::registry::registry ();
        }
        catch (const std::exception& e)
        {
            Py_DECREF (ret);
            mobius::py::set_runtime_error (e.what ());
            ret = nullptr;
        }
    }

    return reinterpret_cast <PyObject *> (ret);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>registry</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<core_os_win_registry_registry_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot core_os_win_registry_registry_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("\n--\n\nWindows' registry class")},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {Py_tp_new, reinterpret_cast<void *> (tp_new)},
    {Py_tp_getset, reinterpret_cast<void *> (tp_getset)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec core_os_win_registry_registry_spec = {
    .name = "mobius.core.os.win.registry.registry",
    .basicsize = sizeof (core_os_win_registry_registry_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE,
    .slots = core_os_win_registry_registry_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for core_os_win_registry_registry
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_core_os_win_registry_registry_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *core_os_win_registry_registry_type = nullptr;

    if (!core_os_win_registry_registry_type)
        core_os_win_registry_registry_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&core_os_win_registry_registry_spec));

    return core_os_win_registry_registry_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>registry</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_core_os_win_registry_registry_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_core_os_win_registry_registry_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>registry</i> Python object from C++ object
// @param obj C++ object
// @return New registry object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::core::os::win::registry::registry& obj)
{
    return mobius::py::to_pyobject_nullable <core_os_win_registry_registry_o> (obj, get_core_os_win_registry_registry_type ());
}

} // namespace mobius::py
