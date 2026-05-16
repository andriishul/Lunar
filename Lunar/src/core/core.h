#pragma once
#include "export.hpp"
#include "log.h"
#include "file.hpp"

#include <cstdint>
#include <cstddef>
#include <string>
#include <functional>
#include <memory>

template<typename ... Args>
using event = std::function<void(Args...)>;
typedef event<> void_event; 

//
#define bind_mem_fn(mem_func, ptr) \
    [ptr](auto&&... args) { \
        static_assert(std::is_pointer_v<std::decay_t<decltype(ptr)>>, "bind_mem_fn <ptr> must be a pointer"); \
        return (ptr->*mem_func)(std::forward<decltype(args)>(args)...); \
    }

