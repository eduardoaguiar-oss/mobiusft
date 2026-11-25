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
// @file log.cc C++ API <i>mobius.core.event.log</i> class wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "log.hpp"
#include <mobius/core/string_functions.hpp>
#include <pycall.hpp>
#include <pylist.hpp>
#include <pymobius.hpp>
#include "api_dataholder.hpp"

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create dataholder from event object
// @param event Event object
// @return New Python object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
_event_as_dataholder (const mobius::core::event &event)
{
    api_dataholder_o *pyobj = api_dataholder_new ();

    if (pyobj)
    {
        api_dataholder_setattr (pyobj, "type", static_cast<int> (event.get_type ()));
        api_dataholder_setattr (pyobj, "timestamp", event.get_timestamp ());
        api_dataholder_setattr (pyobj, "filename", event.get_filename ());
        api_dataholder_setattr (pyobj, "funcname", event.get_funcname ());
        api_dataholder_setattr (pyobj, "line_number", event.get_line_number ());
        api_dataholder_setattr (pyobj, "text", event.get_text ());
    }

    return reinterpret_cast<PyObject *> (pyobj);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>error</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_error (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_log_o *> (self)->obj,
            &mobius::core::log::error,
            mobius::py::get_line_number (),
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>warning</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_warning (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_log_o *> (self)->obj,
            &mobius::core::log::warning,
            mobius::py::get_line_number (),
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>info</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_info (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_log_o *> (self)->obj,
            &mobius::core::log::info,
            mobius::py::get_line_number (),
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>development</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_development (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_log_o *> (self)->obj,
            &mobius::core::log::development,
            mobius::py::get_line_number (),
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>debug</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_debug (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_log_o *> (self)->obj,
            &mobius::core::log::debug,
            mobius::py::get_line_number (),
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>has_errors</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_has_errors (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_log_o *> (self)->obj, &mobius::core::log::has_errors);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>set_debug</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set_debug (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_flag = mobius::py::get_arg<bool> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_log_o *> (self)->obj,
            &mobius::core::log::set_debug,
            arg_flag
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_events</i> method implementation
// @param self object
// @param args argument list
// @return category list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_events (PyObject *self, PyObject *)
{
    PyObject *ret = nullptr;

    try
    {
        ret = mobius::py::pylist_from_cpp_container (
            reinterpret_cast<core_log_o *> (self)->obj->get_events (),
            _event_as_dataholder
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Methods structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef tp_methods[] = {
    {"error", tp_f_error, METH_O, "error(text)\n--\n\nAdd error event"},
    {"warning", tp_f_warning, METH_O, "warning(text)\n--\n\nAdd warning event"},
    {"info", tp_f_info, METH_O, "info(text)\n--\n\nAdd info event"},
    {"development", tp_f_development, METH_O, "development(text)\n--\n\nAdd development event"},
    {"debug", tp_f_debug, METH_O, "debug(text)\n--\n\nAdd debug event"},
    {"has_errors", tp_f_has_errors, METH_NOARGS, "has_errors()\n--\n\nCheck if an error has occurred"},
    {"set_debug", tp_f_set_debug, METH_O, "set_debug(flag)\n--\n\nSet debug flag"},
    {"get_events", tp_f_get_events, METH_NOARGS, "get_events()\n--\n\nGet events"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>log</i> Constructor
// @param type Type object
// @param args Argument list
// @param kwds Keywords dict
// @return new <i>log</i> object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_new (PyTypeObject *type, PyObject *, PyObject *)
{
    // Create object
    core_log_o *ret = reinterpret_cast<core_log_o *> (type->tp_alloc (type, 0));

    if (ret)
    {
        try
        {
            ret->obj = new mobius::core::log (mobius::py::get_filename (), mobius::py::get_funcname ());
        }
        catch (const std::exception &e)
        {
            Py_DECREF (ret);
            mobius::py::set_runtime_error (e.what ());
            ret = nullptr;
        }
    }

    return reinterpret_cast<PyObject *> (ret);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>log</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<core_log_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot core_log_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("mobius.core.log()\n\n--\n\nLog class")},
    {Py_tp_new, reinterpret_cast<void *> (tp_new)},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec core_log_spec = {
    .name = "mobius.core.event.log",
    .basicsize = sizeof (core_log_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE,
    .slots = core_log_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for core_log
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_core_log_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *core_log_type = nullptr;

    if (!core_log_type)
        core_log_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&core_log_spec));

    return core_log_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>log</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_core_log_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_core_log_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>log</i> Python object from C++ object
// @param obj C++ object
// @return New log object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::core::log &obj)
{
    return mobius::py::to_pyobject<core_log_o> (obj, get_core_log_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>logf</b> function implementation
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
func_logf (PyObject *, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        mobius::core::log log (mobius::py::get_filename (), mobius::py::get_funcname ());
        auto line_number = mobius::py::get_line_number ();

        if (mobius::core::string::startswith (arg_text, "ERR "))
            log.error (line_number, arg_text.substr (4));

        else if (mobius::core::string::startswith (arg_text, "WRN "))
            log.warning (line_number, arg_text.substr (4));

        else if (mobius::core::string::startswith (arg_text, "INF "))
            log.info (line_number, arg_text.substr (4));

        else if (mobius::core::string::startswith (arg_text, "DEV "))
            log.development (line_number, arg_text.substr (4));

        else if (mobius::core::string::startswith (arg_text, "DBG "))
            log.debug (line_number, arg_text.substr (4));

        else
            log.info (line_number, arg_text);

        // return None
        return mobius::py::pynone ();
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>set_logfile_path</b> function implementation
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
func_set_logfile_path (PyObject *, PyObject *arg)
{
    try
    {
        auto arg_path = mobius::py::get_arg<std::string> (arg);
        return mobius::py::call_function (mobius::core::set_logfile_path, arg_path);
    }
    catch (...)
    {
        return nullptr;
    }
}

} // namespace mobius::py
