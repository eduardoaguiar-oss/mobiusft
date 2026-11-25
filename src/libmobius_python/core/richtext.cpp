// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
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
// along with this program. If not, see <https://www.gnu.org/licenses/>.
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @file richtext.cpp C++ API <i>mobius.core.richtext</i> class wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "richtext.hpp"
#include "pod/data.hpp"
#include "pod/map.hpp"
#include <pylist.hpp>
#include <pymobius.hpp>
#include <pycall.hpp>

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>clear</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_clear (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::clear);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>size</i> method implementation
// @param self Object
// @return None
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_size (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::size);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_segments</i> method implementation
// @param self Object
// @return None
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_segments (PyObject *self, PyObject *)
{
    auto t = [] (const mobius::core::richtext::segment &s) { return std::make_pair (s.type, s.metadata); };

    try
    {
        return mobius::py::pylist_from_cpp_pair_transform (
            reinterpret_cast<core_richtext_o *> (self)->obj->get_segments (),
            [] (auto f) { return mobius::py::to_pyobject (f); },
            pymobius_core_pod_map_to_python,
            t
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>begin_bold</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_begin_bold (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::begin_bold
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>begin_italic</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_begin_italic (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::begin_italic
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>begin_link</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_begin_link (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_url = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_richtext_o *> (self)->obj,
            &mobius::core::richtext::begin_link,
            arg_url
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>begin_message_bubble</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_begin_message_bubble (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_timestamp = mobius::py::get_arg<std::string> (args, 0);
        auto arg_author = mobius::py::get_arg<std::string> (args, 1);

        return mobius::py::call_method (
            reinterpret_cast<core_richtext_o *> (self)->obj,
            &mobius::core::richtext::begin_message_bubble,
            arg_timestamp,
            arg_author
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>begin_strikethrough</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_begin_strikethrough (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::begin_strikethrough
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>begin_underline</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_begin_underline (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::begin_underline
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>end_bold</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_end_bold (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::end_bold);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>end_italic</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_end_italic (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::end_italic
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>end_link</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_end_link (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::end_link);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>end_message_bubble</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_end_message_bubble (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::end_message_bubble
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>end_strikethrough</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_end_strikethrough (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::end_strikethrough
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>end_underline</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_end_underline (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::end_underline
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_text</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_text (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_richtext_o *> (self)->obj,
            &mobius::core::richtext::add_text,
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_system_text</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_system_text (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_richtext_o *> (self)->obj,
            &mobius::core::richtext::add_system_text,
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_newline</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_newline (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::add_newline
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_emoji</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_emoji (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_richtext_o *> (self)->obj,
            &mobius::core::richtext::add_emoji,
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_flag</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_flag (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<core_richtext_o *> (self)->obj,
            &mobius::core::richtext::add_flag,
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>to_html</i> method implementation
// @param self Object
// @return HTML markup text
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_to_html (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::to_html);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>to_markdown</i> method implementation
// @param self Object
// @return MarkDown markup text
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_to_markdown (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<core_richtext_o *> (self)->obj,
        &mobius::core::richtext::to_markdown
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>to_latex</i> method implementation
// @param self Object
// @return LaTeX markup text
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_to_latex (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::to_latex);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>to_pango</i> method implementation
// @param self Object
// @return Pango markup text
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_to_pango (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::to_pango);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>to_pod</i> method implementation
// @param self Object
// @param args Argument list
// @return POD representation
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_to_pod (PyObject *self, PyObject *)
{
    return mobius::py::call_method (reinterpret_cast<core_richtext_o *> (self)->obj, &mobius::core::richtext::to_pod);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Methods structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef tp_methods[] = {
    {"add_emoji", tp_f_add_emoji, METH_O, "add_emoji(id)\n--\n\nAdd emoji char"},
    {"add_flag", tp_f_add_flag, METH_O, "add_flag(id)\n--\n\nAdd flag char"},
    {"add_newline", tp_f_add_newline, METH_NOARGS, "add_newline()\n--\n\nAdd newline"},
    {"add_system_text", tp_f_add_system_text, METH_O, "add_system_text(text)\n--\n\nAdd system text"},
    {"add_text", tp_f_add_text, METH_O, "add_text(text)\n--\n\nAdd normal text"},
    {"clear", tp_f_clear, METH_NOARGS, "clear()\n--\n\nClear content"},
    {"begin_bold", tp_f_begin_bold, METH_NOARGS, "begin_bold()\n--\n\nBegin bold"},
    {"begin_italic", tp_f_begin_italic, METH_NOARGS, "begin_italic()\n--\n\nBegin italic"},
    {"begin_link", tp_f_begin_link, METH_O, "begin_link(url)\n--\n\nBegin link"},
    {"begin_message_bubble",
     tp_f_begin_message_bubble,
     METH_VARARGS,
     "begin_message_bubble(timestamp,author)\n--\n\nAdd reply"},
    {"begin_strikethrough", tp_f_begin_strikethrough, METH_NOARGS, "begin_strikethrough()\n--\n\nBegin strikethrough"},
    {"begin_underline", tp_f_begin_underline, METH_NOARGS, "begin_underline()\n--\n\nBegin underline"},
    {"end_bold", tp_f_end_bold, METH_NOARGS, "end_bold()\n--\n\nEnd bold text"},
    {"end_italic", tp_f_end_italic, METH_NOARGS, "end_italic()\n--\n\nEnd italic text"},
    {"end_link", tp_f_end_link, METH_NOARGS, "end_link()\n--\n\nEnd link"},
    {"end_message_bubble", tp_f_end_message_bubble, METH_NOARGS, "end_message_bubble()\n--\n\nEnd message bubble"},
    {"end_strikethrough", tp_f_end_strikethrough, METH_NOARGS, "end_strikethrough()\n--\n\nEnd strikethrough"},
    {"end_underline", tp_f_end_underline, METH_NOARGS, "end_underline()\n--\n\nEnd underline"},
    {"get_segments", tp_f_get_segments, METH_NOARGS, "get_segments()\n--\n\nGet segments"},
    {"size", tp_f_size, METH_NOARGS, "size()\n--\n\nGet size"},
    {"to_html", tp_f_to_html, METH_NOARGS, "to_html()\n--\n\nConvert richtext to HTML"},
    {"to_markdown", tp_f_to_markdown, METH_NOARGS, "to_markdown()\n--\n\nConvert richtext to Markdown"},
    {"to_latex", tp_f_to_latex, METH_NOARGS, "to_latex()\n--\n\nConvert richtext to LaTeX"},
    {"to_pango", tp_f_to_pango, METH_NOARGS, "to_pango()\n--\n\nConvert richtext to Pango"},
    {"to_pod", tp_f_to_pod, METH_NOARGS, "to_pod()\n--\n\nConvert richtext to POD"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>richtext</i> Constructor
// @param type Type object
// @param args Argument list
// @param kwds Keywords dict
// @return new <i>richtext</i> object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_new (PyTypeObject *, PyObject *args, PyObject *)
{
    PyObject *ret = nullptr;

    try
    {
        mobius::core::richtext rt;

        if (mobius::py::get_arg_size (args) > 0)
            rt = pymobius_core_richtext_from_python (mobius::py::get_arg (args, 0));

        ret = to_pyobject (rt);
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>richtext</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<core_richtext_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot core_richtext_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("mobius.core.richtext()\n\n--\n\nRichText class")},
    {Py_tp_new, reinterpret_cast<void *> (tp_new)},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec core_richtext_spec = {
    .name = "mobius.core.richtext",
    .basicsize = sizeof (core_richtext_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE,
    .slots = core_richtext_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for core_richtext
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_core_richtext_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *core_richtext_type = nullptr;

    if (!core_richtext_type)
        core_richtext_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&core_richtext_spec));

    return core_richtext_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>richtext</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_core_richtext_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_core_richtext_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>richtext</i> Python object from C++ object
// @param obj C++ object
// @return New richtext object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::core::richtext &obj)
{
    return mobius::py::to_pyobject_nullable<core_richtext_o> (obj, get_core_richtext_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>richtext</i> C++ object from Python object
// @param value Python value
// @return Richtext object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::richtext
pymobius_core_richtext_from_pyobject (PyObject *value)
{
    return mobius::py::from_pyobject<core_richtext_o> (value, get_core_richtext_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>richtext</i> C++ object from Python value
// @param value Python value
// @return Richtext object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
mobius::core::richtext
pymobius_core_richtext_from_python (PyObject *value)
{
    auto data = mobius::py::from_pyobject<mobius::core::pod::data> (value);
    return mobius::core::richtext (std::vector<mobius::core::pod::map> (data));
}

} // namespace mobius::py
