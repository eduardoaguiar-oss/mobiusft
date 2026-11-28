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
// @brief  C++ API module wrapper
// @author Eduardo Aguiar
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
#include <pymobius.hpp>
#include <mobius/framework/config.hpp>
#include "core/pod/data.hpp"
#include <pycallback.hpp>
#include <pyfunction.hpp>
#include <pycall.hpp>

namespace mobius::py
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>has_config</b> function implementation
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
f_framework_has_config (PyObject *, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_function (mobius::framework::has_config, arg_name);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>set_config</b> function implementation
// @param args Argument list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
f_framework_set_config (PyObject *, PyObject *args)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (args, 0);
        auto arg_value = mobius::py::get_arg<mobius::core::pod::data> (args, 1);

        return mobius::py::call_function (mobius::framework::set_config, arg_name, arg_value);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>get_config</b> function implementation
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
f_framework_get_config (PyObject *, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_function (mobius::framework::get_config, arg_name);
    }
    catch (...)
    {
        return nullptr;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>remove_config</b> function implementation
// @param arg Argument
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
PyObject *
f_framework_remove_config (PyObject *, PyObject *arg)
{
    try
    {
        auto arg_name = mobius::py::get_arg<std::string> (arg);

        return mobius::py::call_function (mobius::framework::remove_config, arg_name);
    }
    catch (...)
    {
        return nullptr;
    }
}

namespace
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>config-set</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class config_set_callback
{
  public:
    config_set_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (const std::string &name, const mobius::core::pod::data &value)
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (name), mobius::py::pymobius_core_pod_data_to_python (value));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<config_set_callback> cb_3_ ("config-set");

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief <b>config-remove</b> event callback
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
class config_remove_callback
{
  public:
    config_remove_callback (PyObject *f)
        : f_ (f)
    {
    }

    void
    operator() (const std::string &name)
    {
        mobius::py::GIL_guard gil_guard;

        f_ (mobius::py::to_pyobject (name));
    }

  private:
    mobius::py::function f_;
};

mobius::py::callback<config_remove_callback> cb_4_ ("config-remove");

} // namespace

} // namespace mobius::py
