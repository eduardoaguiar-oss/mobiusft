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
// @file registry_key.cpp
// @brief C++ API <i>mobius.core.os.win.registry.registry_key</i> class wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "registry_key.hpp"
#include "registry_value.hpp"
#include "registry_data.hpp"
#include <pycall.hpp>
#include <stdexcept>

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>classname</i> Attribute getter
// @param self Object
// @return <i>classname</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_classname (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::get_classname
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>last_modification_time</i> Attribute getter
// @param self Object
// @return <i>last_modification_time</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_last_modification_time (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::get_last_modification_time
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>name</i> Attribute getter
// @param self Object
// @return <i>name</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_name (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::get_name
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>subkeys</i> Attribute getter
// @param self Object
// @return <i>subkeys</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_subkeys (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::get_subkeys
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>values</i> Attribute getter
// @param self Object
// @return <i>values</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_values (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::get_values
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>name</i> Attribute setter
// @param self Object
// @param value New value
// @return 0 on success, -1 on error
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static int
tp_setter_name (PyObject *self, PyObject *value, void *)
{
    return mobius::py::generic_setter<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::set_name, value
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Getters and setters structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyGetSetDef tp_getset[] =
{
    {"classname", tp_getter_classname, nullptr, "class name", nullptr},
    {"last_modification_time", tp_getter_last_modification_time, nullptr, "last modification date/time", nullptr},
    {"name", tp_getter_name, tp_setter_name, "key name", nullptr},
    {"subkeys", tp_getter_subkeys, nullptr, "subkeys", nullptr},
    {"values", tp_getter_values, nullptr, "values", nullptr},
    {nullptr, nullptr, nullptr, nullptr, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_key</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_key (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_key = mobius::py::get_arg<mobius::core::os::win::registry::registry_key> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::add_key, arg_key
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>clear_keys</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_clear_keys (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::clear_keys
    );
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

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_data_by_mask, arg_mask
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_data_by_name</i> method implementation
// @param self Object
// @param arg Argument
// @return data
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_data_by_name (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_data_by_name, arg_name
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
// @return data
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_data_by_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_path = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_data_by_path, arg_path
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

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_key_by_mask, arg_mask
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_key_by_name</i> method implementation
// @param self Object
// @param arg Argument
// @return key
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_key_by_name (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_key_by_name, arg_name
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
// @return key
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_key_by_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_path = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_key_by_path, arg_path
        );
    }
    catch (...)
    {
        return nullptr;
    }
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

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_value_by_mask, arg_mask
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_value_by_name</i> method implementation
// @param self Object
// @param arg Argument
// @return value
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_value_by_name (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_value_by_name, arg_name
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
// @return value
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_value_by_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_path = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::get_value_by_path, arg_path
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>has_subkeys</i> method implementation
// @param self Object
// @return true if key has at least one subkey, false otherwise
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_has_subkeys (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_os_win_registry_registry_key_o> (
        self, &mobius::core::os::win::registry::registry_key::has_subkeys
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_key</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_key (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_os_win_registry_registry_key_o> (
            self, &mobius::core::os::win::registry::registry_key::remove_key, arg_name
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
    {"add_key", tp_f_add_key, METH_O, "add_key(key)\n--\n\nadd a subkey"},
    {"clear_keys", tp_f_clear_keys, METH_NOARGS, "clear_keys()\n--\n\nclear all keys"},
    {"get_data_by_mask", tp_f_get_data_by_mask, METH_O, "get_data_by_mask(mask)\n--\n\nget data by mask"},
    {"get_data_by_name", tp_f_get_data_by_name, METH_O, "get_data_by_name(name)\n--\n\nget data by name"},
    {"get_data_by_path", tp_f_get_data_by_path, METH_O, "get_data_by_path(path)\n--\n\nget data by path"},
    {"get_key_by_mask", tp_f_get_key_by_mask, METH_O, "get_key_by_mask(mask)\n--\n\nget keys by mask"},
    {"get_key_by_name", tp_f_get_key_by_name, METH_O, "get_key_by_name(name)\n--\n\nget key by name"},
    {"get_key_by_path", tp_f_get_key_by_path, METH_O, "get_key_by_path(path)\n--\n\nget key by path"},
    {"get_value_by_mask", tp_f_get_value_by_mask, METH_O, "get_value_by_mask(mask)\n--\n\nget values by mask"},
    {"get_value_by_name", tp_f_get_value_by_name, METH_O, "get_value_by_name(name)\n--\n\nget value by name"},
    {"get_value_by_path", tp_f_get_value_by_path, METH_O, "get_value_by_path(path)\n--\n\nget value by path"},
    {"has_subkeys", tp_f_has_subkeys, METH_NOARGS, "has_subkeys()\n--\n\ncheck if key has subkeys"},
    {"remove_key", tp_f_remove_key, METH_O, "remove_key(name)\n--\n\nremove subkey"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>registry_key</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<core_os_win_registry_registry_key_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot core_os_win_registry_registry_key_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("\n--\n\nregistry_key class")},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {Py_tp_getset, reinterpret_cast<void *> (tp_getset)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec core_os_win_registry_registry_key_spec = {
    .name = "mobius.core.os.win.registry.registry_key",
    .basicsize = sizeof (core_os_win_registry_registry_key_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE | Py_TPFLAGS_DISALLOW_INSTANTIATION,
    .slots = core_os_win_registry_registry_key_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for core_os_win_registry_registry_key
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_core_os_win_registry_registry_key_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *core_os_win_registry_registry_key_type = nullptr;

    if (!core_os_win_registry_registry_key_type)
        core_os_win_registry_registry_key_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&core_os_win_registry_registry_key_spec));

    return core_os_win_registry_registry_key_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>registry_key</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_core_os_win_registry_registry_key_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_core_os_win_registry_registry_key_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>registry_key</i> Python object from C++ object
// @param obj C++ object
// @return New registry_key object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::core::os::win::registry::registry_key& obj)
{
    return mobius::py::to_pyobject_nullable <core_os_win_registry_registry_key_o> (obj, get_core_os_win_registry_registry_key_type ());
}

} // namespace mobius::py
