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
// @file item.cc C++ API <i>mobius.framework.model.item</i> class wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include "item.hpp"
#include "ant.hpp"
#include "case.hpp"
#include "core/database/transaction.hpp"
#include "core/datasource/datasource.hpp"
#include "core/pod/data.hpp"
#include "event.hpp"
#include "evidence.hpp"
#include <functional>
#include <pycallback.hpp>
#include <pydict.hpp>
#include <pyfunction.hpp>
#include <pygil.hpp>
#include <pylist.hpp>
#include <pymobius.hpp>
#include <pyobject.hpp>
#include <pycall.hpp>

namespace mobius::py
{
namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>case</i> Attribute getter
// @param self Object
// @return <i>case</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_case (PyObject *self, void *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_case
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>category</i> Attribute getter
// @param self Object
// @return <i>category</i> attribute
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_getter_category (PyObject *self, void *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_category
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
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_uid
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Getters and setters structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyGetSetDef tp_getset[] = {
    {"case", tp_getter_case, nullptr, "Case object", nullptr},
    {"category", tp_getter_category, nullptr, "Category", nullptr},
    {"uid", tp_getter_uid, nullptr, "Unique ID", nullptr},
    {nullptr, nullptr, nullptr, nullptr, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_event</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_event (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_text = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::add_event,
            arg_text
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>add_evidence</i> method implementation
// @param self Object
// @param args Argument list
// @return New evidence object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_add_evidence (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_evidence = mobius::py::get_arg<mobius::framework::model::evidence> (args, 0);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::add_evidence,
            arg_evidence
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>count_evidences</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_count_evidences (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_type = mobius::py::get_arg<std::string> (args, 0, std::string ());

        if (arg_type.empty ())
            return mobius::py::call_method (
                reinterpret_cast<framework_model_item_o *> (self)->obj,
                static_cast<std::int64_t (mobius::framework::model::item::*) () const> (
                    &mobius::framework::model::item::count_evidences
                )
            );

        else
            return mobius::py::call_method (
                reinterpret_cast<framework_model_item_o *> (self)->obj,
                static_cast<std::int64_t (mobius::framework::model::item::*) (const std::string &) const> (
                    &mobius::framework::model::item::count_evidences
                ),
                arg_type
            );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>count_evidences_grouped</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_count_evidences_grouped (PyObject *self, PyObject *)
{
    try
    {
        return mobius::py::pydict_from_cpp_container (
            reinterpret_cast<framework_model_item_o *> (self)->obj->count_evidences_grouped ()
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>create_data_path</i> method implementation
// @param self Object
// @param arg Argument
// @return full path
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_create_data_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_rpath = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::create_data_path,
            arg_rpath
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>expand_masks</i> method implementation
// @param self object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_expand_masks (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::expand_masks
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_ants</i> method implementation
// @param self Object
// @param args Argument list
// @return Executed ANTs
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_ants (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_ants
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_attribute</i> method implementation
// @param self Object
// @param arg Argument
// @return attribute value
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_attribute (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            static_cast<mobius::core::pod::data (mobius::framework::model::item::*) (const std::string &) const> (
                &mobius::framework::model::item::get_attribute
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
// @param self object
// @param args argument list
// @return map containing attributes' IDs and values
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_attributes (PyObject *self, PyObject *)
{
    try
    {
        return mobius::py::pydict_from_cpp_container (
            reinterpret_cast<framework_model_item_o *> (self)->obj->get_attributes ()
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_child_count</i> method implementation
// @param self Object
// @return children count
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_child_count (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_child_count
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_children</i> method implementation
// @param self Object
// @return children
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_children (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_children
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_data_path</i> method implementation
// @param self Object
// @param arg Argument
// @return full path
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_data_path (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_rpath = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::get_data_path,
            arg_rpath
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_datasource</i> method implementation
// @param self Object
// @param args Argument list
// @return Datasource object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_datasource (PyObject *self, PyObject *)
{
    try
    {
        return pymobius_core_datasource_datasource_to_pyobject (
            reinterpret_cast<framework_model_item_o *> (self)->obj->get_datasource ()
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_events</i> method implementation
// @param self Object
// @return Events
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_events (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_events
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_evidences</i> method implementation
// @param self Object
// @param args Argument list
// @return None
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_evidences (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_type = mobius::py::get_arg<std::string> (args, 0, std::string ());

        if (arg_type.empty ())
            return mobius::py::call_method (
                reinterpret_cast<framework_model_item_o *> (self)->obj,
                static_cast<std::vector<mobius::framework::model::evidence> (mobius::framework::model::item::*) ()
                                const> (&mobius::framework::model::item::get_evidences)
            );

        else
            return mobius::py::call_method (
                reinterpret_cast<framework_model_item_o *> (self)->obj,
                static_cast<std::vector<mobius::framework::model::evidence> (mobius::framework::model::item::*) (
                    const std::string &
                ) const> (&mobius::framework::model::item::get_evidences),
                arg_type
            );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>get_parent</i> method implementation
// @param self Object
// @return parent, if exists
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_get_parent (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::get_parent
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>has_ant</i> method implementation
// @param self Object
// @param arg Argument
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_has_ant (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::has_ant,
            arg_id
        );
    }
    catch (...)
    {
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
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::has_attribute,
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>has_datasource</i> method implementation
// @param self Object
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_has_datasource (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::has_datasource
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>move</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_move (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_idx = mobius::py::get_arg<std::int32_t> (args, 0);
        auto arg_parent = mobius::py::get_arg<mobius::framework::model::item> (args, 1);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::move,
            arg_idx,
            arg_parent
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>new_child</i> method implementation
// @param self Object
// @param args Argument list
// @return new item
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_new_child (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_category = mobius::py::get_arg<std::string> (args, 0);
        auto arg_idx = mobius::py::get_arg<std::int32_t> (args, 1, -1);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::new_child,
            arg_category,
            arg_idx
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>new_evidence</i> method implementation
// @param self Object
// @param args Argument list
// @return New evidence object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_new_evidence (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_type = mobius::py::get_arg<std::string> (args, 0);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::new_evidence,
            arg_type
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>new_transaction</i> method implementation
// @param self object
// @param args argument list
// @return new transaction object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_new_transaction (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::new_transaction
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::remove
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_ants</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_ants (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::remove_ants
    );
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
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::remove_attribute,
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_datasource</i> method implementation
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_datasource (PyObject *self, PyObject *)
{
    return mobius::py::call_method (
        reinterpret_cast<framework_model_item_o *> (self)->obj,
        &mobius::framework::model::item::remove_datasource
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>remove_evidences</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_remove_evidences (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_type = mobius::py::get_arg<std::string> (args, 0, std::string ());

        if (arg_type.empty ())
            return mobius::py::call_method (
                reinterpret_cast<framework_model_item_o *> (self)->obj,
                static_cast<void (mobius::framework::model::item::*) ()> (
                    &mobius::framework::model::item::remove_evidences
                )
            );

        else
            return mobius::py::call_method (
                reinterpret_cast<framework_model_item_o *> (self)->obj,
                static_cast<void (mobius::framework::model::item::*) (const std::string &)> (
                    &mobius::framework::model::item::remove_evidences
                ),
                arg_type
            );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>reset_ant</i> method implementation
// @param self Object
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_reset_ant (PyObject *self, PyObject *arg)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::reset_ant,
            arg_id
        );
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>set_ant</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set_ant (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_id = mobius::py::get_arg<std::string> (args, 0);
        auto arg_name = mobius::py::get_arg<std::string> (args, 1);
        auto arg_version = mobius::py::get_arg<std::string> (args, 2);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::set_ant,
            arg_id,
            arg_name,
            arg_version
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
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::set_attribute,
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
// @brief <i>set_datasource</i> method implementation
// @param self Object
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_f_set_datasource (PyObject *self, PyObject *args)
{
    try
    {
        auto arg_datasource = mobius::py::get_arg_as_cpp (args, 0, pymobius_core_datasource_datasource_from_pyobject);

        return mobius::py::call_method (
            reinterpret_cast<framework_model_item_o *> (self)->obj,
            &mobius::framework::model::item::set_datasource,
            arg_datasource
        );
    }
    catch (const std::exception &e)
    {
        mobius::py::set_invalid_type_error (e.what ());
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Methods structure
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyMethodDef tp_methods[] = {
    {"add_event", tp_f_add_event, METH_O, "add_event(text)\n--\n\nAdd event"},
    {"add_evidence", tp_f_add_evidence, METH_O, "add_evidence(e)\n--\n\nAdd evidence"},
    {"count_evidences", tp_f_count_evidences, METH_NOARGS, "count_evidences()\n--\n\nCount all evidences"},
    {"count_evidences", tp_f_count_evidences, METH_O, "count_evidences(type)\n--\n\nCount evidences by type"},
    {"count_evidences_grouped",
     tp_f_count_evidences_grouped,
     METH_NOARGS,
     "count_evidences_grouped()\n--\n\nCount evidences grouped by type"},
    {"create_data_path",
     tp_f_create_data_path,
     METH_O,
     "create_data_path(rpath)\n--\n\ncreate path inside item data folder"},
    {"expand_masks", tp_f_expand_masks, METH_NOARGS, "expand_masks()\n--\n\nexpand attributes masks"},
    {"get_ants", tp_f_get_ants, METH_NOARGS, "get_ants()\n--\n\nGet ANTs"},
    {"get_attribute", tp_f_get_attribute, METH_O, "get_attribute(id)\n--\n\nget attribute value"},
    {"get_attributes", tp_f_get_attributes, METH_NOARGS, "get_attributes()\n--\n\nget attributes"},
    {"get_child_count", tp_f_get_child_count, METH_NOARGS, "get_child_count()\n--\n\nGet childre count"},
    {"get_children", tp_f_get_children, METH_NOARGS, "get_children()\n--\n\nGet children"},
    {"get_data_path", tp_f_get_data_path, METH_O, "get_data_path(rpath)\n--\n\nget path inside item data folder"},
    {"get_datasource", tp_f_get_datasource, METH_NOARGS, "get_datasource()\n--\n\nget datasource"},
    {"get_events", tp_f_get_events, METH_NOARGS, "get_events()\n--\n\nGet events"},
    {"get_evidences", tp_f_get_evidences, METH_NOARGS, "get_evidences()\n--\n\nGet evidences"},
    {"get_evidences", tp_f_get_evidences, METH_O, "get_evidences(type)\n--\n\nGet evidences by type"},
    {"get_parent", tp_f_get_parent, METH_NOARGS, "get_parent()\n--\n\nGet parent"},
    {"has_ant", tp_f_has_ant, METH_O, "has_ant(id)\n--\n\nCheck if ANT has been executed"},
    {"has_attribute", tp_f_has_attribute, METH_O, "has_attribute(id)\n--\n\ncheck if attribute exists"},
    {"has_datasource", tp_f_has_datasource, METH_NOARGS, "has_datasource()\n--\n\ncheck if item has datasource"},
    {"move", tp_f_move, METH_VARARGS, "move(idx,parent)\n--\n\nMove item"},
    {"new_child", tp_f_new_child, METH_VARARGS, "new_child(category,idx)\n--\n\nCreate new child"},
    {"new_evidence", tp_f_new_evidence, METH_O, "new_evidence(type)\n--\n\nCreate new evidence"},
    {"new_transaction",
     tp_f_new_transaction,
     METH_NOARGS,
     "new_transaction()\n--\n\ncreate new transaction for case database"},
    {"remove", tp_f_remove, METH_NOARGS, "remove()\n--\n\nRemove item"},
    {"remove_ants", tp_f_remove_ants, METH_NOARGS, "remove_ants()\n--\n\nRemove ANTs"},
    {"remove_attribute", tp_f_remove_attribute, METH_O, "remove_attribute(id)\n--\n\nremove attribute"},
    {"remove_datasource", tp_f_remove_datasource, METH_NOARGS, "remove_datasource()\n--\n\nremove datasource"},
    {"remove_evidences", tp_f_remove_evidences, METH_NOARGS, "remove_evidences()\n--\n\nRemove all evidences"},
    {"remove_evidences", tp_f_remove_evidences, METH_O, "remove_evidences(type)\n--\n\nRemove evidences by type"},
    {"reset_ant", tp_f_reset_ant, METH_O, "reset_ant(id)\n--\n\nReset ANT"},
    {"set_ant", tp_f_set_ant, METH_VARARGS, "set_ant(id,name,version)\n--\n\nSet ANT"},
    {"set_attribute", tp_f_set_attribute, METH_VARARGS, "set_attribute(id,value)\n--\n\nset attribute value"},
    {"set_datasource", tp_f_set_datasource, METH_O, "set_datasource(datasource)\n--\n\nset datasource"},
    {nullptr, nullptr, 0, nullptr}, // sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>item</i> deallocator
// @param self Object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static void
tp_dealloc (PyObject *self)
{
    auto py_self = reinterpret_cast<framework_model_item_o *> (self);
    delete py_self->obj;
    py_self->obj = nullptr;

    PyTypeObject *type = Py_TYPE (self);
    type->tp_free (self);
    Py_DECREF (type);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>item</i> getattro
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
        // search first for item.__dict__ internal values, such as tp_getset
        // and tp_methods entries
        ret = PyObject_GenericGetAttr (o, name);

        if (ret == nullptr)
        {
            mobius::py::reset_error ();

            // search item.attributes, using item.get_attribute (name)
            auto self = reinterpret_cast<framework_model_item_o *> (o);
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
// @brief <i>item</i> setattro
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

            auto self = reinterpret_cast<framework_model_item_o *> (o);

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

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>item</i> tp_richcompare
// @param py_a Item Object
// @param py_b Item Object
// @param op Operation
// @return Either Py_True or Py_False
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyObject *
tp_richcompare (PyObject *py_a, PyObject *py_b, int op)
{
    PyObject *ret = nullptr;

    if (!pymobius_framework_model_item_check (py_a) || !pymobius_framework_model_item_check (py_b))
        ret = mobius::py::py_false ();

    else
    {
        auto a = *(reinterpret_cast<framework_model_item_o *> (py_a)->obj);
        auto b = *(reinterpret_cast<framework_model_item_o *> (py_b)->obj);
        bool rc = false;

        switch (op)
        {
            case Py_EQ:
                rc = (a == b);
                break;

            case Py_NE:
                rc = (a != b);
                break;

            case Py_LT:
                rc = (a < b);
                break;

            case Py_LE:
                rc = (a <= b);
                break;

            case Py_GT:
                rc = (a > b);
                break;

            case Py_GE:
                rc = (a >= b);
                break;
        }

        ret = rc ? mobius::py::py_true () : mobius::py::py_false ();
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <i>item</i> tp_hash
// @param self Item Object
// @return Item hash
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static Py_hash_t
tp_hash (PyObject *self)
{
    // As negative value indicates error, return non-negative value
    return std::abs (
        static_cast<Py_hash_t> (
            std::hash<mobius::framework::model::item> {}(*(reinterpret_cast<framework_model_item_o *> (self)->obj))
        )
    );
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type Slots
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Slot framework_model_item_slots[] = {
    {Py_tp_dealloc, reinterpret_cast<void *> (tp_dealloc)},
    {Py_tp_doc, const_cast<char *> ("mobius.framework.model.item(c,uid)\n\n--\n\nitem class")},
    {Py_tp_getset, reinterpret_cast<void *> (tp_getset)},
    {Py_tp_getattro, reinterpret_cast<void *> (tp_getattro)},
    {Py_tp_hash, reinterpret_cast<void *> (tp_hash)},
    {Py_tp_setattro, reinterpret_cast<void *> (tp_setattro)},
    {Py_tp_richcompare, reinterpret_cast<void *> (tp_richcompare)},
    {Py_tp_methods, reinterpret_cast<void *> (tp_methods)},
    {0, nullptr} // Sentinel
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Type specification
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
static PyType_Spec framework_model_item_spec = {
    .name = "mobius.framework.model.item",
    .basicsize = sizeof (framework_model_item_o),
    .itemsize = 0,
    .flags = Py_TPFLAGS_DEFAULT | Py_TPFLAGS_BASETYPE | Py_TPFLAGS_IMMUTABLETYPE | Py_TPFLAGS_DISALLOW_INSTANTIATION,
    .slots = framework_model_item_slots,
};

} // namespace

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get the type object for framework_model_item
// @return PyTypeObject pointer
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyTypeObject *
get_framework_model_item_type ()
{
    // @brief Pointer to hold the heap-allocated type
    static PyTypeObject *framework_model_item_type = nullptr;

    if (!framework_model_item_type)
        framework_model_item_type = reinterpret_cast<PyTypeObject *> (PyType_FromSpec (&framework_model_item_spec));

    return framework_model_item_type;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Check if value is an instance of <i>item</i>
// @param value Python value
// @return true/false
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
bool
pymobius_framework_model_item_check (PyObject *value)
{
    return mobius::py::isinstance (value, get_framework_model_item_type ());
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create <i>item</i> Python object from C++ object
// @param obj C++ object
// @return New item object
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
to_pyobject (const mobius::framework::model::item &obj)
{
    return mobius::py::to_pyobject_nullable<framework_model_item_o> (obj, get_framework_model_item_type ());
}

} // namespace mobius::py

namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>attribute-modified</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class attribute_modified_callback
{
  public:
    attribute_modified_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (
        const mobius::framework::model::item &item,
        const std::string &id,
        const mobius::core::pod::data &old_value,
        const mobius::core::pod::data &new_value
    )
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (item),
            mobius::py::to_pyobject (id),
            mobius::py::to_pyobject (old_value),
            mobius::py::to_pyobject (new_value));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<attribute_modified_callback> cb_1_ ("attribute-modified");

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>attribute-removed</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class attribute_removed_callback
{
  public:
    attribute_removed_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (
        const mobius::framework::model::item &item, const std::string &id, const mobius::core::pod::data &old_value
    )
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (item), mobius::py::to_pyobject (id), mobius::py::to_pyobject (old_value));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<attribute_removed_callback> cb_2_ ("attribute-removed");

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>datasource-modified</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class datasource_modified_callback
{
  public:
    datasource_modified_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (const mobius::framework::model::item &item, const mobius::core::datasource::datasource &datasource)
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (item), pymobius_core_datasource_datasource_to_pyobject (datasource));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<datasource_modified_callback> cb_3_ ("datasource-modified");

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>datasource-removed</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class datasource_removed_callback
{
  public:
    datasource_removed_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (const mobius::framework::model::item &item)
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (item));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<datasource_removed_callback> cb_4_ ("datasource-removed");

} // namespace
