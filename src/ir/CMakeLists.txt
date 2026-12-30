cpp20_add_module(ir
    SOURCES Dump.cpp IR.cpp IRBuilder.cpp Verifier.cpp
    HEADERS Dump.h IR.h IRBuilder.h Verifier.h
    DEPENDS utils
)
