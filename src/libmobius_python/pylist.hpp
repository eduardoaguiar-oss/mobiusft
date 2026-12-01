#ifndef LIBMOBIUS_PYTHON_PYLIST_HPP
#define LIBMOBIUS_PYTHON_PYLIST_HPP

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

#include <mobius/core/exception.inc>
#include <pymobius.hpp>
#include <stdexcept>
#include <string>
#include <vector>

namespace mobius::py
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python list from C++ vector
// @param v C++ vector of type T
// @return Python list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename T>
PyObject *
to_pyobject (const std::vector<T> &v)
{
    PyObject *ret = PyList_New (static_cast<Py_ssize_t> (v.size ()));
    if (!ret)
        return nullptr;

    for (std::size_t i = 0; i < v.size (); ++i)
    {
        PyObject *py_item = to_pyobject (v[i]);

        if (!py_item)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

            PyList_SET_ITEM (ret, static_cast<Py_ssize_t> (i), py_item);
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create std::vector<U> from PyList
// @param value Python list
// @return std::vector<U>
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename U>
struct pyobject_converter<std::vector<U>>
{
    static std::vector<U>
    from (PyObject *value)
    {
        if (!PyList_Check (value))
            throw std::invalid_argument (
                MOBIUS_EXCEPTION_MSG ("invalid argument type: " + get_type_name (value)));

        const Py_ssize_t size = PyList_Size (value);
        std::vector<U> ret;
        ret.reserve (static_cast<std::size_t> (size));

        for (Py_ssize_t i = 0; i < size; ++i)
        {
            PyObject *item = PyList_GetItem (value, i);   // borrowed reference

            if (!item)
                throw std::runtime_error (
                    MOBIUS_EXCEPTION_MSG ("failed to get list item"));

            ret.push_back (from_pyobject<U> (item));
        }

        return ret;
    }
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python list from a C++ vector of pairs
// @param vec C++ vector of pairs
// @return Python list of 2-tuples
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename K, typename V>
PyObject *
to_pyobject (const std::vector<std::pair<K, V>> &vec)
{
    PyObject *ret = PyList_New (static_cast<Py_ssize_t> (vec.size ()));

    if (!ret)
        return nullptr;

    for (std::size_t i = 0; i < vec.size (); ++i)
    {
        PyObject *py_item = PyTuple_New (2);

        if (!py_item)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

        PyObject *py_first = to_pyobject (vec[i].first);

        if (!py_first)
        {
            Py_DECREF (py_item);
            Py_CLEAR (ret);
            return nullptr;
        }

        PyObject *py_second = to_pyobject (vec[i].second);

        if (!py_second)
        {
            Py_DECREF (py_first);
            Py_DECREF (py_item);
            Py_CLEAR (ret);
            return nullptr;
        }

        // PyTuple_SetItem steals the reference — no Py_DECREF needed
        PyTuple_SetItem (py_item, 0, py_first);
        PyTuple_SetItem (py_item, 1, py_second);

        PyList_SET_ITEM (ret, static_cast<Py_ssize_t> (i), py_item);
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python list from C++ container
// @param container C++ container
// @return Python list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C>
PyObject *
pylist_from_cpp_container (const C &container)
{
    PyObject *ret = PyList_New (static_cast<Py_ssize_t> (container.size ()));
    if (!ret)
        return nullptr;

    std::size_t i = 0;

    for (const auto &item : container)
    {
        PyObject *py_item = to_pyobject (item);

        if (!py_item)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

        PyList_SET_ITEM (ret, static_cast<Py_ssize_t> (i), py_item);
        ++i;
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python list from C++ container
// @param container C++ container
// @param pyfunc Function to convert C++ items to Python objects
// @return Python list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C, typename F>
PyObject *
pylist_from_cpp_container (const C &container, F pyfunc)
{
    PyObject *ret = PyList_New (0);

    if (!ret)
        return nullptr;

    for (const auto &item : container)
    {
        PyObject *py_item = pyfunc (item);

        if (!py_item)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

        PyList_Append (ret, py_item);
        Py_DECREF (py_item);
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new C++ vector from Python list
// @param container C++ container
// @param cppfunc Function to Python objects to C++ items
// @return Vector
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename F>
auto
pylist_to_cpp_container (PyObject *list, F cppfunc) -> std::vector<decltype (cppfunc (nullptr))>
{
    std::vector<decltype (cppfunc (nullptr))> v;

    if (!PyList_Check (list))
        throw std::invalid_argument (MOBIUS_EXCEPTION_MSG ("object is not a list"));

    Py_ssize_t size = PyList_Size (list);
    if (size == -1)
        throw std::invalid_argument (MOBIUS_EXCEPTION_MSG (get_error_message ()));

    for (Py_ssize_t i = 0; i < size; i++)
    {
        PyObject *py_item = PyList_GetItem (list, i);

        if (!py_item)
            throw std::runtime_error (MOBIUS_EXCEPTION_MSG (get_error_message ()));

        v.push_back (cppfunc (py_item));
    }

    return v;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python list from C++ pair container
// @param container C++ container
// @return Python list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C>
PyObject *
pylist_from_cpp_pair_container (const C &container)
{
    PyObject *ret = PyList_New (0);

    if (!ret)
        return nullptr;

    for (const auto &p : container)
    {
        PyObject *py_item = PyTuple_New (2);

        if (!py_item)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

        PyTuple_SetItem (py_item, 0, to_pyobject (p.first));
        PyTuple_SetItem (py_item, 1, to_pyobject (p.second));

        PyList_Append (ret, py_item);
        Py_DECREF (py_item);
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Create new Python list from C++ pair container
// @param container C++ container
// @param pyf1 Function to convert first value
// @param pyf2 Function to convert second value
// @param transform Function to transform C++ item to pair
// @return Python list
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename C, typename F1, typename F2, typename T>
PyObject *
pylist_from_cpp_pair_transform (const C &container, F1 pyf1, F2 pyf2, T transform)
{
    PyObject *ret = PyList_New (0);

    if (!ret)
        return nullptr;

    for (const auto &item : container)
    {
        auto p = transform (item);
        PyObject *py_item = PyTuple_New (2);

        if (!py_item)
        {
            Py_CLEAR (ret);
            return nullptr;
        }

        PyTuple_SetItem (py_item, 0, pyf1 (p.first));
        PyTuple_SetItem (py_item, 1, pyf2 (p.second));

        PyList_Append (ret, py_item);
        Py_DECREF (py_item);
    }

    return ret;
}

} // namespace mobius::py

#endif
