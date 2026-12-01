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
// @brief C++ API module wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "writer.hpp"
#include <pymobius.hpp>
#include <pycall.hpp>

namespace mobius::py
{
namespace
{

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>flush</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_flush (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_writer_o> (self, &mobius::core::io::writer::flush);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>is_rewindable</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_is_rewindable (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_writer_o> (self, &mobius::core::io::writer::is_rewindable);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>is_seekable</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_is_seekable (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_writer_o> (self, &mobius::core::io::writer::is_seekable);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>rewind</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_rewind (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_writer_o> (self, &mobius::core::io::writer::rewind);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>seek</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_seek (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_offset = mobius::py::get_arg<mobius::core::io::writer::offset_type> (args, 0);
        auto arg_whence = mobius::py::get_arg<std::int16_t> (args, 1);

        // convert 'whence' argument
        mobius::core::io::writer::whence_type w;

        if (arg_whence == 0)
            w = mobius::core::io::writer::whence_type::beginning;

        else if (arg_whence == 1)
            w = mobius::core::io::writer::whence_type::current;

        else if (arg_whence == 2)
            w = mobius::core::io::writer::whence_type::end;

        else
        {
            mobius::py::set_value_error ("invalid 'whence' argument");
            return nullptr;
        }

        return mobius::py::call_method<core_io_writer_o> (self, &mobius::core::io::writer::seek, arg_offset, w);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>skip</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_skip (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_size = mobius::py::get_arg<std::uint64_t> (arg);

        return mobius::py::call_method<core_io_writer_o> (self, &mobius::core::io::writer::skip, arg_size);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>tell</i> method implementation
// @param self Object
// @return Writing position to the beginning of data
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_tell (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_writer_o> (self, &mobius::core::io::writer::tell);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>write</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_write (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_data = mobius::py::get_arg<mobius::core::bytearray> (arg);

        return mobius::py::call_method_nogil<core_io_writer_o> (self, &mobius::core::io::writer::write, arg_data);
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
    {"flush", tp_f_flush, METH_NOARGS, "flush()\n--\n\nFlush data to writer"},
    {"is_rewindable", tp_f_is_rewindable, METH_NOARGS, "is_rewindable()\n--\n\nCheck if writer is rewindable"},
    {"is_seekable", tp_f_is_seekable, METH_NOARGS, "is_seekable()\n--\n\nCheck if writer is seekable"},
    {"rewind", tp_f_rewind, METH_NOARGS, "rewind()\n--\n\nSet write position to the beginning of data"},
    {"seek", tp_f_seek, METH_VARARGS, "seek(offset,w)\n--\n\nSet write position"},
    {"skip", tp_f_skip, METH_O, "skip(size)\n--\n\nSkip n bytes from current writing position"},
    {"tell", tp_f_tell, METH_NOARGS, "tell()\n--\n\nGet writing position"},
    {"write", tp_f_write, METH_O, "write(data)\n--\n\nWrite bytes to writer"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>writer</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<core_io_writer_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot core_io_writer_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("core.io.writer()\n\n--\n\ncore.io.writer class")},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec core_io_writer_spec = {
    .name = "mobius.core.io.writer",
    .basicsize = sizeof (core_io_writer_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE | Py_TPFLAGS_DISALLOW_INSTANTIATION,
    .slots = core_io_writer_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for core_io_writer
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_core_io_writer_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *core_io_writer_type = nullptr;

    if (!core_io_writer_type)
        core_io_writer_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&core_io_writer_spec));

    return core_io_writer_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>writer</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_core_io_writer_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_core_io_writer_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>writer</i> Python object from C++ object
// @param obj C++ object
// @return New writer object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::core::io::writer& obj)
{
    return mobius::py::to_pyobject_nullable <core_io_writer_o> (obj, get_core_io_writer_type ());
}

} // namespace mobius::py
