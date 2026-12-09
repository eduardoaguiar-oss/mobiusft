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
// @file map.cc C++ API <i>mobius.core.pod.map</i> class wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "map.hpp"
#include <mobius/core/string_functions.hpp>
#include <stdexcept>
#include "api_dataholder.hpp"
#include "data.hpp"
#include "pyobject.hpp"
#include <pydict.hpp>
#include <pytuple.hpp>
#include <pycall.hpp>

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create Python object from POD map
// @param value POD map
// @return Python object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
map_to_object (const mobius::core::pod::map &value)
{
    api_dataholder_o *data = api_dataholder_new ();

    for (const auto &p : value)
    {
        if (p.first != ".object")
            api_dataholder_setattr (data, p.first, mobius::py::to_pyobject (p.second));
    }

    return reinterpret_cast<PyObject *> (data);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>map</i> from Python object
// @param obj Python object
// @return POD map
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static mobius::core::pod::map
map_from_object (PyObject *obj)
{
    mobius::core::pod::map map;
    mobius::py::pyobject py_obj (obj, true);

    for (const auto &[key, value] : py_obj.get_attributes ())
    {
        if (
            !mobius::core::string::startswith (key, "__") && value && // not null
            !value.is_callable () &&                                  // eliminate functions
            obj != value                                              // eliminate self references
        )
            map.set (key, mobius::py::from_pyobject<mobius::core::pod::data> (value));
    }

    map.set (".object", mobius::core::pod::data ());

    return map;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>contains</i> method implementation
// @param self Object
// @param arg Argument
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_contains (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_key = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_pod_map_o> (self, &mobius::core::pod::map::contains, arg_key);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get</i> method implementation
// @param self Object
// @param args Argument list
// @return Data object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_key = mobius::py::get_arg<std::string> (args, 0);
        auto arg_varg = mobius::py::get_arg<mobius::core::pod::data> (args, 1, mobius::core::pod::data ());

        return mobius::py::call_method<core_pod_map_o> (
            self,
            static_cast<mobius::core::pod::data (mobius::core::pod::map::*) (
                const std::string &,
                const mobius::core::pod::data &
            ) const> (&mobius::core::pod::map::get),
            arg_key,
            arg_varg
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_size</i> method implementation
// @param self Object
// @return Number of items
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_size (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_pod_map_o> (self, &mobius::core::pod::map::get_size);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_values</i> method implementation
// @param self Object
// @return Map content as pairs
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_values (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_pod_map_o> (self, &mobius::core::pod::map::get_values);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_key = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method<core_pod_map_o> (self, &mobius::core::pod::map::remove, arg_key);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>set</i> method implementation
// @param self Object
// @param args Argument list
// @return None
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_key = mobius::py::get_arg<std::string> (args, 0);
        auto arg_value = mobius::py::get_arg<mobius::core::pod::data> (args, 1);

        return mobius::py::call_method<core_pod_map_o> (self, &mobius::core::pod::map::set, arg_key, arg_value);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>to_python</i> method implementation
// @param self Object
// @param args Argument list
// @return Data object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_to_python (PyObject *self, PyObject *)
{
    PyObject *ret = nullptr;

    try
    {
        ret = mobius::py::pydict_from_cpp_container (
            *reinterpret_cast<core_pod_map_o *> (self)->obj,
            mobius::py::pymobius_core_pod_data_to_python
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>update</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_update (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_map = mobius::py::get_arg<mobius::core::pod::map> (arg);

        return mobius::py::call_method<core_pod_map_o> (self, &mobius::core::pod::map::update, arg_map);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Methods structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef tp_methods[] = {
    {"contains", tp_f_contains, METH_O, "contains(key)\n--\n\nCheck if map contains a given key"},
    {"get", tp_f_get, METH_VARARGS, "get(key,varg)\n--\n\nGet item"},
    {"get_size", tp_f_get_size, METH_NOARGS, "get_size()\n--\n\nGet map size"},
    {"get_values", tp_f_get_values, METH_NOARGS, "get_values()\n--\n\nGet map size"},
    {"remove", tp_f_remove, METH_O, "remove(key)\n--\n\nRemove item"},
    {"set", tp_f_set, METH_VARARGS, "set(key,value)\n--\n\nSet item"},
    {"to_python", tp_f_to_python, METH_NOARGS, "to_python()\n--\n\nConvert map to pydict"},
    {"update", tp_f_update, METH_O, "update(map)\n--\n\nUpdate map"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>map</i> Constructor
// @param type Type object
// @param args Argument list
// @param kwds Keywords dict
// @return new <i>map</i> object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_new (PyTypeObject *, PyObject *args, PyObject *)
{
    PyObject *ret = nullptr;

    try
    {
        mobius::core::pod::map map;

        if (mobius::py::get_arg_size (args) > 0)
            map = mobius::py::get_arg<mobius::core::pod::map> (args, 0);

        ret = mobius::py::to_pyobject (map);
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>map</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<core_pod_map_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot core_pod_map_slots[] = {
    {Py_tp_base, reinterpret_cast<void *> (mobius::py::get_core_pod_data_type ())},
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_new, reinterpret_cast<void *> (tp_new)},
    {Py_tp_doc, const_cast<char *> ("\n--\n\ncore.pod.nmap class")},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec core_pod_map_spec = {
    .name = "mobius.core.pod.map",
    .basicsize = sizeof (core_pod_map_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE,
    .slots = core_pod_map_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for core_pod_map
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_core_pod_map_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *core_pod_map_type = nullptr;

    if (!core_pod_map_type)
        core_pod_map_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&core_pod_map_spec));

    return core_pod_map_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>map</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_core_pod_map_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_core_pod_map_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>map</i> Python object from C++ object
// @param map POD map object
// @return new map object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::core::pod::map &map)
{
    PyObject *ret = nullptr;

    if (map.contains (".object"))
        ret = map_to_object (map);

    else
        ret = mobius::py::to_pyobject<core_pod_map_o> (map, get_core_pod_map_type ());

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create pure Python object from C++ object
// @param map POD map object
// @return Dict object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
pymobius_core_pod_map_to_python (const mobius::core::pod::map &map)
{
    PyObject *ret = nullptr;

    try
    {
        ret = mobius::py::pydict_from_cpp_container (map, mobius::py::pymobius_core_pod_data_to_python);
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>map</i> C++ object from Python object
// @param py_value Python object
// @return map object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::pod::map
pymobius_core_pod_map_from_pyobject (PyObject *py_value)
{
    mobius::core::pod::map map;

    if (pymobius_core_pod_map_check (py_value))
        map = *(reinterpret_cast<core_pod_map_o *> (py_value)->obj);

    else if (PyDict_Check (py_value))
    {
        PyObject *key, *value;
        Py_ssize_t pos = 0;

        while (PyDict_Next (py_value, &pos, &key, &value))
        {
            auto cpp_key = mobius::py::from_pyobject<std::string> (key);
            auto cpp_value = mobius::py::from_pyobject<mobius::core::pod::data> (value);

            map.set (cpp_key, cpp_value);
        }
    }

    // Read attributes from Python object
    else
        map = map_from_object (py_value);

    return map;
}

} // namespace mobius::py
