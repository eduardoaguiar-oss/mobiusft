#ifndef LIBMOBIUS_PYTHON_PYCALL_HPP
#define LIBMOBIUS_PYTHON_PYCALL_HPP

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
#include "pymobius.hpp"
#include "pygil.hpp"
#include "pylist.hpp"
#include "pydict.hpp"
#include <functional>
#include <tuple>
#include <type_traits>

namespace mobius::py
{
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Generic getter for C++ member function
// @tparam obj_type Type of the C++ object
// @tparam method_type Type of the C++ member function
// @param obj C++ object or reference
// @param method C++ member function to call
// @return Python object representing the result of the C++ member function
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename o_type, typename method_type>
PyObject *
generic_getter (PyObject *self, method_type method)
{
    try
    {
        return mobius::py::to_pyobject (std::invoke (method, reinterpret_cast<o_type *> (self)->obj));
    }
    catch (const std::exception &e)
    {
        set_runtime_error (e.what ());
    }
    catch (...)
    {
        set_runtime_error ("unknown C++ exception");
    }

    return nullptr;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// Extracts the parameter type of a non-const, non-noexcept member function.
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename Method>
struct member_function_arg;

template <typename R, typename C, typename Arg>
struct member_function_arg<R (C::*)(Arg)>
{
    using type = Arg;
};

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Call a C++ setter, converting the Python object to the setter's
//        parameter type via from_pyobject<T>.
//
// The parameter type T is deduced from the setter's signature. Type
// validation is delegated to from_pyobject<T>, which throws on mismatch.
//
// @param self   Python object
// @param method Pointer to the C++ setter method
// @param value  Python object to convert and pass to the setter
// @return 0 on success, -1 on error (with a Python exception set)
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename o_type, typename method_type>
    requires std::is_member_function_pointer_v<method_type>
int
generic_setter (PyObject *self, method_type method, PyObject *value)
{
    using setter_arg_type = std::decay_t<typename member_function_arg<method_type>::type>;

    // If it is a delete operation, then return with error
    if (value == nullptr)
    {
        mobius::py::set_invalid_type_error ("cannot delete attribute");
        return -1;
    }

    // Call the C++ setter
    try
    {
        std::invoke (method, reinterpret_cast<o_type *> (self)->obj, from_pyobject<setter_arg_type> (value));        
        return 0;
    }
    catch (const std::exception &e)
    {
        mobius::py::set_runtime_error (e.what ());
        return -1;
    }
    catch (...)
    {
        mobius::py::set_runtime_error ("unknown C++ exception");
        return -1;
    }
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Call C++ object member function with arguments, handling exceptions
// and converting the result to a Python object
//
// @tparam o_type Type of the C++ object
// @tparam func_type Type of the C++ member function
// @tparam Args Types of the arguments to pass to the C++ function
// @param self Pointer to the PyObject
// @param f Pointer to the C++ member function to call
// @param args Arguments to pass to the C++ function
// @return Python object representing the result of the C++ function, including void
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename o_type, typename func_type, typename... Args>
PyObject *
call_method (PyObject *self, func_type &&f, Args &&...args)
{
    PyObject *ret = nullptr;

    try
    {
        using result_type = std::invoke_result_t<func_type, decltype(reinterpret_cast<o_type *> (self)->obj), Args...>;

        if constexpr (std::is_void_v<result_type>)
        {
            std::invoke (f, reinterpret_cast<o_type *> (self)->obj, std::forward<Args> (args)...);
            ret = pynone ();
        }
        else
        {
            ret = to_pyobject (std::invoke (f, reinterpret_cast<o_type *>(self)->obj, std::forward<Args> (args)...));
        }
    }
    catch (const std::exception &e)
    {
        set_runtime_error (e.what ());
    }
    catch (...)
    {
        set_runtime_error ("unknown C++ exception");
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Call C++ object member function with arguments, handling exceptions
// and converting the result to a Python object, releasing the GIL during the call
//
// @tparam o_type Type of the C++ object
// @tparam func_type Type of the C++ member function
// @tparam Args Types of the arguments to pass to the C++ function
// @param self Pointer to the PyObject
// @param f Pointer to the C++ member function to call
// @param args Arguments to pass to the C++ function
// @return Python object representing the result of the C++ function, including void
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename o_type, typename func_type, typename... Args>
PyObject *
call_method_nogil (PyObject *self, func_type &&f, Args &&...args)
{
    PyObject *ret = nullptr;

    try
    {
        using result_type = std::invoke_result_t<func_type, decltype(reinterpret_cast<o_type *> (self)->obj), Args...>;

        if constexpr (std::is_void_v<result_type>)
        {
            {
                mobius::py::GIL gil_release;
                (reinterpret_cast<o_type *> (self)->obj->*f) (std::forward<Args> (args)...);
            }
            ret = pynone ();
        }
        else
        {
            ret = to_pyobject (
                mobius::py::GIL ()((reinterpret_cast<o_type *>(self)->obj->*f) (std::forward<Args> (args)...))
            );
        }
    }
    catch (const std::exception &e)
    {
        set_runtime_error (e.what ());
    }
    catch (...)
    {
        set_runtime_error ("unknown C++ exception");
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Call C++ function and convert result to Python object
// @tparam func_type Type of the C++ function
// @tparam Args Types of the arguments to pass to the C++ function
// @param f Pointer to the C++ function to call
// @param args Arguments to pass to the C++ function
// @return Python object representing the result of the C++ function, including void
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename func_type, typename... Args>
PyObject *
call_function (func_type &&f, Args &&...args)
{
    PyObject *ret = nullptr;

    try
    {
        using result_type = std::invoke_result_t<func_type, Args...>;

        if constexpr (std::is_void_v<result_type>)
        {
            f (std::forward<Args> (args)...);
            ret = pynone ();
        }
        else
        {
            ret = to_pyobject (f (std::forward<Args> (args)...));
        }
    }
    catch (const std::exception &e)
    {
        set_runtime_error (e.what ());
    }
    catch (...)
    {
        set_runtime_error ("unknown C++ exception");
    }

    return ret;
}

// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
// @brief Call C++ function and convert result to Python object, releasing the GIL during the call
// @tparam func_type Type of the C++ function
// @tparam Args Types of the arguments to pass to the C++ function
// @param f Pointer to the C++ function to call
// @param args Arguments to pass to the C++ function
// @return Python object representing the result of the C++ function, including void
// =-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=
template <typename func_type, typename... Args>
PyObject *
call_function_nogil (func_type &&f, Args &&...args)
{
    PyObject *ret = nullptr;

    try
    {
        using result_type = std::invoke_result_t<func_type, Args...>;

        if constexpr (std::is_void_v<result_type>)
        {
            {
                mobius::py::GIL gil;
                f (std::forward<Args> (args)...);
            }
            ret = pynone ();
        }
        else
        {
            ret = to_pyobject (mobius::py::GIL () (f (std::forward<Args> (args)...)));
        }
    }
    catch (const std::exception &e)
    {
        set_runtime_error (e.what ());
    }
    catch (...)
    {
        set_runtime_error ("unknown C++ exception");
    }

    return ret;
}

} // namespace mobius::py

#endif
