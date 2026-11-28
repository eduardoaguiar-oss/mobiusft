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
#include "reader.hpp"
#include <mobius/core/exception.inc>
#include <mobius/core/io/bytearray_io.hpp>
#include <pygil.hpp>
#include <stdexcept>
#include <pycall.hpp>

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>size</i> Attribute getter
// @param self Object
// @return <i>size</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_size (PyObject *self, void *)
{
    return mobius::py::generic_getter<core_io_reader_o> (self, &mobius::core::io::reader::get_size);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Getters and setters structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyGetSetDef tp_getset[] = {
    {"size", tp_getter_size, nullptr, "Size in bytes", nullptr},
    {nullptr, nullptr, nullptr, nullptr, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>eof</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_eof (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::eof);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_block_size</i> method implementation
// @param self Object
// @return Block size in bytes
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_block_size (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::get_block_size);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_size</i> method implementation
// @param self Object
// @return Size in bytes
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_size (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::get_size);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>is_rewindable</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_is_rewindable (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::is_rewindable);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>is_seekable</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_is_seekable (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::is_seekable);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>is_sizeable</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_is_sizeable (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::is_sizeable);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>read</i> method implementation
// @param self Object
// @param arg Argument
// @return Data
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_read (PyObject *self, PyObject *arg)
{
    try
    {
        auto cpp_self = reinterpret_cast<core_io_reader_o *> (self)->obj;
        auto arg_size = (arg) ? mobius::py::get_arg<std::uint64_t> (arg) : cpp_self->get_size () - cpp_self->tell ();

        return mobius::py::call_method_nogil<core_io_reader_o> (self, &mobius::core::io::reader::read, arg_size);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>rewind</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_rewind (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::rewind);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief seek method
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_seek (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_offset = mobius::py::get_arg<std::int64_t> (args, 0);
        auto arg_whence = mobius::py::get_arg<std::uint32_t> (args, 1, 0);

        // convert 'whence' argument
        mobius::core::io::reader::whence_type w;

        if (arg_whence == 0)
            w = mobius::core::io::reader::whence_type::beginning;

        else if (arg_whence == 1)
            w = mobius::core::io::reader::whence_type::current;

        else if (arg_whence == 2)
            w = mobius::core::io::reader::whence_type::end;

        else
        {
            mobius::py::set_value_error ("invalid 'whence' argument");
            return nullptr;
        }

        return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::seek, arg_offset, w);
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

        return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::skip, arg_size);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>tell</i> method implementation
// @param self Object
// @return Read position to the beginning of data
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_tell (PyObject *self, PyObject *)
{
    return mobius::py::call_method<core_io_reader_o> (self, &mobius::core::io::reader::tell);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Methods structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef tp_methods[] =
{
    {"eof", tp_f_eof, METH_NOARGS, "eof()\n--\n\nCheck if end-of-file indicator is set"},
    {"get_block_size", tp_f_get_block_size, METH_NOARGS, "get_block_size()\n--\n\nGet default block size"},
    {"get_size", tp_f_get_size, METH_NOARGS, "get_size()\n--\n\nGet size"},
    {"is_rewindable", tp_f_is_rewindable, METH_NOARGS, "is_rewindable()\n--\n\nCheck if reader is rewindable"},
    {"is_seekable", tp_f_is_seekable, METH_NOARGS, "is_seekable()\n--\n\nCheck if reader is seekable"},
    {"is_sizeable", tp_f_is_sizeable, METH_NOARGS, "is_sizeable()\n--\n\nCheck if reader is sizeable"},
    {"read", tp_f_read, METH_O, "read(size)\n--\n\nRead bytes from reader"},
    {"rewind", tp_f_rewind, METH_NOARGS, "rewind()\n--\n\nSet read position to the beginning of data"},
    {"seek", tp_f_seek, METH_VARARGS, "seek(offset,w)\n--\n\nSet read position"},
    {"skip", tp_f_skip, METH_O, "skip(size)\n--\n\nSkip n bytes from current read position"},
    {"tell", tp_f_tell, METH_NOARGS, "tell()\n--\n\nGet read position"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>reader</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<core_io_reader_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot core_io_reader_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("mobius.core.io.reader()\n\n--\n\nreader class")},
    {Py_tp_getset, reinterpret_cast<void *> (tp_getset)},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec core_io_reader_spec = {
    .name = "mobius.core.io.reader",
    .basicsize = sizeof (core_io_reader_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE | Py_TPFLAGS_IMMUTABLETYPE | Py_TPFLAGS_DISALLOW_INSTANTIATION,
    .slots = core_io_reader_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for core_io_reader
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_core_io_reader_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *core_io_reader_type = nullptr;

    if (!core_io_reader_type)
        core_io_reader_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&core_io_reader_spec));

    return core_io_reader_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>reader</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_core_io_reader_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_core_io_reader_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>reader</i> Python object from C++ object
// @param obj C++ object
// @return New reader object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::core::io::reader& obj)
{
    return mobius::py::to_pyobject_nullable <core_io_reader_o> (obj, get_core_io_reader_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>core.io.reader</i> C++ object from Python object
// @param value Python value
// @return core.io.reader object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::io::reader
pymobius_core_io_reader_from_pyobject (PyObject *value)
{
    mobius::core::io::reader reader;

    if (pymobius_core_io_reader_check (value))
        reader = *(reinterpret_cast<core_io_reader_o *> (value)->obj);

    else if (mobius::py::pybytes_check (value))
    {
        auto bytearray = mobius::py::from_pyobject<mobius::core::bytearray> (value);
        reader = mobius::core::io::new_bytearray_reader (bytearray);
    }

    else if (mobius::py::pystring_check (value))
    {
        mobius::core::bytearray data (mobius::py::from_pyobject<std::string> (value));
        reader = mobius::core::io::new_bytearray_reader (data);
    }

    else
        throw std::invalid_argument (MOBIUS_EXCEPTION_MSG ("argument must be either reader or bytes"));

    return reader;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>mobius.core.io.new_slice_reader</b> function
// @param self function object
// @param args argument list
// @return Python object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
f_core_io_new_slice_reader (PyObject *, PyObject *args)
{
    try
    {
        auto arg_reader = mobius::py::get_arg<mobius::core::io::reader> (args, 0);
        auto arg_pos = mobius::py::get_arg<std::int64_t> (args, 1);
        auto arg_end = mobius::py::get_arg<std::int64_t> (args, 2, -1);

        return mobius::py::call_function (mobius::core::io::new_slice_reader, arg_reader, arg_pos, arg_end);
    }
    catch (...)
    {
        return nullptr;
    }
}

} // namespace mobius::py
