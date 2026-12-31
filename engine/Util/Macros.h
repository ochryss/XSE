#pragma once
// https://stackoverflow.com/a/55595102
#include <type_traits>
#define IS_OVERRIDEN(Base, Child, Func) (std::is_base_of<Base, Child>::value && !std::is_same<decltype(&Base::Func), decltype(&Child::Func)>::value)

#define ENUMERATE_COMPONENT_EVENTS(f)\
    f(Update)\
    f(AlwaysUpdate)\
    f(UnlockedUpdate)\
    f(Render)\

#define __end__