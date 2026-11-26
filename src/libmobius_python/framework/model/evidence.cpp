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
// @file evidence.cc C++ API <i>mobius.framework.model.evidence</i> class
//! wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "evidence.hpp"
#include "api_dataholder.hpp"
#include "case.hpp"
#include "core/pod/data.hpp"
#include "item.hpp"
#include <pycall.hpp>
#include <pydict.hpp>
#include <pylist.hpp>
#include <pyset.hpp>

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create dataholder from evidence::source object
// @param source Evidence source object
// @return New Python object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
_evidence_source_as_dataholder (const mobius::framework::model::evidence::source &source)
{
    api_dataholder_o *pyobj = api_dataholder_new ();

    if (pyobj)
    {
        api_dataholder_setattr (pyobj, "type", static_cast<int> (source.type));
        api_dataholder_setattr (pyobj, "source_uid", source.source_uid);
        api_dataholder_setattr (pyobj, "description", source.description);
    }

    return reinterpret_cast<PyObject *> (pyobj);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>item</i> Attribute getter
// @param self Object
// @return <i>item</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_item (PyObject *self, void *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_evidence_o *> (self)->obj,
        &mobius::framework::model::evidence::get_item
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>type</i> Attribute getter
// @param self Object
// @return <i>type</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_type (PyObject *self, void *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_evidence_o *> (self)->obj,
        &mobius::framework::model::evidence::get_type
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>uid</i> Attribute getter
// @param self Object
// @return <i>uid</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_uid (PyObject *self, void *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_evidence_o *> (self)->obj,
        &mobius::framework::model::evidence::get_uid
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Getters and setters structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyGetSetDef tp_getset[] = {
    {"item", tp_getter_item, nullptr, "Case item", nullptr},
    {"type", tp_getter_type, nullptr, "Evidence type", nullptr},
    {"uid", tp_getter_uid, nullptr, "UID", nullptr},
    {nullptr, nullptr, nullptr, nullptr, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_hash</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_hash (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_type = mobius::py::get_arg<std::string> (args, 0);
        auto arg_value = mobius::py::get_arg<std::string> (args, 1);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::add_hash,
            arg_type,
            arg_value
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_attribute</i> method implementation
// @param self Object
// @param arg Argument
// @return Attribute value
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_attribute (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            static_cast<mobius::core::pod::data (mobius::framework::model::evidence::*) (const std::string &) const> (
                &mobius::framework::model::evidence::get_attribute
            ),
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_attributes</i> method implementation
// @param self Object
// @param args Argument list
// @return Attribute value
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_attributes (PyObject *self, PyObject *)
{
    try
    {
        return mobius::py::pydict_from_cpp_container (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj->get_attributes ()
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_hash</i> method implementation
// @param self Object
// @param arg Argument
// @return Hash or empty string if not found
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_hash (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_type = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::get_hash,
            arg_type
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_hashes</i> method implementation
// @param self Object
// @param args Argument list
// @return Map of hashes
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_hashes (PyObject *self, PyObject *)
{
    try
    {
        return mobius::py::pydict_from_cpp_container (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj->get_hashes ()
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get evidence sources
// @param self Object
// @param args Argument list
// @return List of evidence sources
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_sources (PyObject *self, PyObject *)
{
    try
    {
        return mobius::py::pylist_from_cpp_container (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj->get_sources (),
            _evidence_source_as_dataholder
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_tags</i> method implementation
// @param self Object
// @param args Argument list
// @return Set of evidence tags
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_tags (PyObject *self, PyObject *)
{
    try
    {
        return mobius::py::pyset_from_cpp_container (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj->get_tags ()
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>has_attribute</i> method implementation
// @param self Object
// @param arg Argument
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_has_attribute (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::has_attribute,
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>has_tag</i> method implementation
// @param self Object
// @param arg Argument
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_has_tag (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::has_tag,
            arg_name
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_attribute</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_attribute (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::remove_attribute,
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_hash</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_hash (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_type = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::remove_hash,
            arg_type
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_hashes</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_hashes (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_evidence_o *> (self)->obj,
        &mobius::framework::model::evidence::remove_hashes
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>reset_tag</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_reset_tag (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::reset_tag,
            arg_name
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>set_attribute</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set_attribute (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (args, 0);
        auto arg_value = mobius::py::get_arg<mobius::core::pod::data> (args, 1);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::set_attribute,
            arg_id,
            arg_value
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>set_attributes</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set_attributes (PyObject *self, PyObject *args)
{
    // Parse input args
    std::map<std::string, mobius::core::pod::data> arg_attributes;

    try
    {
        arg_attributes = mobius::py::get_arg_as_cpp_map (
            args,
            0,
            mobius::py::from_pyobject<std::string>,
            mobius::py::from_pyobject<mobius::core::pod::data>
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_invalid_type_error (e.what ());
        return nullptr;
    }

    // Execute C++ function
    try
    {
        reinterpret_cast<framework_model_evidence_o *> (self)->obj->set_attributes (arg_attributes);
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }

    // return None
    return mobius::py::pynone ();
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>set_tag</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set_tag (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_evidence_o *> (self)->obj,
            &mobius::framework::model::evidence::set_tag,
            arg_name
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>set_tag</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set_tags (PyObject *self, PyObject *args)
{
    // Parse input args
    std::set<std::string> arg_tags;

    try
    {
        arg_tags = mobius::py::get_arg_as_cpp_set (args, 0, mobius::py::from_pyobject<std::string>);
    }
    catch (const std::exception &e)
    {
        mobius::py::set_invalid_type_error (e.what ());
        return nullptr;
    }

    // Execute C++ function
    try
    {
        reinterpret_cast<framework_model_evidence_o *> (self)->obj->set_tags (arg_tags);
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }

    // return None
    return mobius::py::pynone ();
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Methods structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef tp_methods[] = {
    {"add_hash", tp_f_add_hash, METH_VARARGS, "add_hash(type,value)\n--\n\nAdd hash"},
    {"get_attribute", tp_f_get_attribute, METH_O, "get_attribute(id)\n--\n\nGet attribute value"},
    {"get_attributes", tp_f_get_attributes, METH_NOARGS, "get_attributes()\n--\n\nGet attributes as dict"},
    {"get_hash", tp_f_get_hash, METH_O, "get_hash(type)\n--\n\nGet hash"},
    {"get_hashes", tp_f_get_hashes, METH_NOARGS, "get_hashes()\n--\n\nGet hashes"},
    {"get_sources", tp_f_get_sources, METH_NOARGS, "get_sources()\n--\n\nGet evidence sources"},
    {"get_tags", tp_f_get_tags, METH_NOARGS, "get_tags()\n--\n\nGet tags"},
    {"has_attribute", tp_f_has_attribute, METH_O, "has_attribute(id)\n--\n\nCheck if attribute exists"},
    {"has_tag", tp_f_has_tag, METH_O, "has_tag(name)\n--\n\nCheck if evidence has a given tag"},
    {"remove_attribute", tp_f_remove_attribute, METH_O, "remove_attribute(id)\n--\n\nRemove attribute"},
    {"remove_hash", tp_f_remove_hash, METH_O, "remove_hash(type)\n--\n\nRemove hash"},
    {"remove_hashes", tp_f_remove_hashes, METH_NOARGS, "remove_hashes()\n--\n\nRemove all hashes"},
    {"reset_tag", tp_f_reset_tag, METH_O, "reset_tag(name)\n--\n\nReset tag"},
    {"set_attribute", tp_f_set_attribute, METH_VARARGS, "set_attribute(id,value)\n--\n\nSet attribute value"},
    {"set_attributes", tp_f_set_attributes, METH_VARARGS, "set_attributes(dict)\n--\n\nSet attributes"},
    {"set_tag", tp_f_set_tag, METH_O, "set_tag(name)\n--\n\nSet tag"},
    {"set_tags", tp_f_set_tags, METH_VARARGS, "Set tags"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>evidence</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<framework_model_evidence_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>evidence</i> getattro
// @param o Object
// @param name Attribute name
// @return Attribute value
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getattro (PyObject *o, PyObject *name)
{
    PyObject *ret = nullptr;

    try
    {
        // search first for evidence.__dict__ internal values, such as tp_getset
        // and tp_methods entries
        ret = PyObject_GenericGetAttr (o, name);

        if (ret == nullptr)
        {
            mobius::py::reset_error ();

            // search item.attributes, using evidence.get_attribute (name)
            auto self = reinterpret_cast<framework_model_evidence_o *> (o);
            auto s_name = mobius::py::from_pyobject<std::string> (name);

            if (self->obj->has_attribute (s_name))
                ret = mobius::py::to_pyobject (self->obj->get_attribute (s_name));

            else
                ret = mobius::py::pynone ();
        }
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>evidence</i> setattro
// @param o Object
// @param name Attribute name
// @param value Attribute value
// @return 0 if success, -1 if error
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static int
tp_setattro (PyObject *o, PyObject *name, PyObject *value)
{
    try
    {
        auto s_name = mobius::py::from_pyobject<std::string> (name);
        PyObject *attr = PyObject_GenericGetAttr (o, name);

        // internal attributes are read only
        if (attr != nullptr)
        {
            Py_DECREF (attr);

            if (value == nullptr)
                mobius::py::set_invalid_type_error ("cannot delete attribute '" + s_name + "'");
            else
                mobius::py::set_invalid_type_error ("cannot set attribute '" + s_name + "'");

            return -1;
        }

        // set attribute
        else
        {
            mobius::py::reset_error ();

            auto self = reinterpret_cast<framework_model_evidence_o *> (o);

            if (value == nullptr)
                self->obj->remove_attribute (s_name);

            else
            {
                auto s_value = mobius::py::from_pyobject<mobius::core::pod::data> (value);
                self->obj->set_attribute (s_name, s_value);
            }
        }
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return -1;
    }

    return 0;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot framework_model_evidence_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("mobius.framework.model.evidence(i,uid)\n\n--\n\nEvidence object")},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {Py_tp_getset, reinterpret_cast<void *> (tp_getset)},
    {Py_tp_getattro, reinterpret_cast<void *> (tp_getattro)},
    {Py_tp_setattro, reinterpret_cast<void *> (tp_setattro)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec framework_model_evidence_spec = {
    .name = "mobius.framework.model.evidence",
    .basicsize = sizeof (framework_model_evidence_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE | Py_TPFLAGS_DISALLOW_INSTANTIATION,
    .slots = framework_model_evidence_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for framework_model_evidence
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_framework_model_evidence_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *framework_model_evidence_type = nullptr;

    if (!framework_model_evidence_type)
        framework_model_evidence_type =
            reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&framework_model_evidence_spec));

    return framework_model_evidence_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>evidence</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_framework_model_evidence_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_framework_model_evidence_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>evidence</i> Python object from C++ object
// @param obj C++ object
// @return New evidence object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::framework::model::evidence &obj)
{
    return mobius::py::to_pyobject_nullable<framework_model_evidence_o> (obj, get_framework_model_evidence_type ());
}

} // namespace mobius::py
