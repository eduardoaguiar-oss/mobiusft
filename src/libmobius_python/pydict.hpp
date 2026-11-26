#ifndef LIBMOBIUS_PYTHON_PYDICT_HPP
#define LIBMOBIUS_PYTHON_PYDICT_HPP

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
#define PY_SSIZE_T_CLEAN // PEP 353

#include <Python.h>
#include <pymobius.hpp>
#include <mobius/core/exception.inc>
#include <concepts>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace mobius::py
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Detects associative containers like std::map, std::unordered_map,
// std::multimap, std::unordered_multimap, and compatible custom types.
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C>
concept associative_container = requires (C c) {
    typename C::key_type;
    typename C::mapped_type;
    typename C::value_type;
    { c.begin () } -> std::same_as<typename C::iterator>;
    { c.end () } -> std::same_as<typename C::iterator>;
} && requires (typename C::value_type v) {
    { v.first };
    { v.second };
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python dict from a C++ associative container
// @param container C++ associative container (map, unordered_map, etc.)
// @return Python dict
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C>
    requires mobius::py::associative_container<C>
PyObject *
to_pyobject (const C &container)
{
    PyObject *ret = PyDict_New ();

    if (!ret)
        return nullptr;

    for (const auto &[key, value] : container)
    {
        PyObject *py_key = to_pyobject (key);

        if (!py_key)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

        PyObject *py_value = to_pyobject (value);

        if (!py_value)
        {
            Py_DECREF (py_key);
            Py_CLEAR (ret);
            return nullptr;
        }

        if (PyDict_SetItem (ret, py_key, py_value) < 0)
        {
            Py_DECREF (py_key);
            Py_DECREF (py_value);
            Py_CLEAR (ret);
            return nullptr;
        }

        Py_DECREF (py_key);
        Py_DECREF (py_value);
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python dict from C++ container
// @param container C++ container
// @return Python dict
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C>
PyObject *
pydict_from_cpp_container (const C &container)
{
    return to_pyobject (container);
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python dict from C++ container
// @param container C++ container
// @param pyfv Function to convert C++ values to Python objects
// @return Python dict
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C, typename FV>
PyObject *
pydict_from_cpp_container (const C &container, FV pyfv)
{
    PyObject *ret = PyDict_New ();

    if (!ret)
        return nullptr;

    for (const auto &p : container)
    {
        PyObject *py_key = to_pyobject (p.first);

        if (!py_key)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

        PyObject *py_value = pyfv (p.second);

        if (!py_value)
        {
            Py_DECREF (py_key);
            Py_CLEAR (ret);
            return nullptr;
        }

        PyDict_SetItem (ret, py_key, py_value);
        Py_DECREF (py_key);
        Py_DECREF (py_value);
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new C++ map from Python dict
// @param py_dict Python dict
// @param cppfunc Function to Python objects to C++ items
// @return Vector
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename F1, typename F2>
auto
pydict_to_cpp_container (PyObject *py_dict, F1 cppfunc1, F2 cppfunc2)
    -> std::map<decltype (cppfunc1 (nullptr)), decltype (cppfunc2 (nullptr))>
{
    std::map<decltype (cppfunc1 (nullptr)), decltype (cppfunc2 (nullptr))> m;

    if (!PyDict_Check (py_dict))
        throw std::invalid_argument (MOBIUS_EXCEPTION_MSG ("argument is not a dict"));

    PyObject *key, *value;
    Py_ssize_t pos = 0;

    while (PyDict_Next (py_dict, &pos, &key, &value))
        m[cppfunc1 (key)] = cppfunc2 (value);

    return m;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Get argument and convert to C++ map, using two functions
// @param args List of arguments
// @param idx Argument number, starting in 0
// @param f1 Conversion function 1
// @param f2 Conversion function 2
// @return C++ map
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename F1, typename F2>
decltype (auto)
get_arg_as_cpp_map (PyObject *args, std::uint32_t idx, F1 f1, F2 f2)
{
    return pydict_to_cpp_container (get_arg (args, idx), f1, f2);
}

} // namespace mobius::py

#endif
