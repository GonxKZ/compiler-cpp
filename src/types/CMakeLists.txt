cpp20_add_module(types
    SOURCES TargetInfo.cpp Type.cpp TypeContext.cpp
    HEADERS TargetInfo.h Type.h TypeContext.h
    DEPENDS utils
)
