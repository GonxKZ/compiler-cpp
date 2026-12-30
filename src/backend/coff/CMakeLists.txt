cpp20_add_module(coff
    SOURCES COFFWriter.cpp ObjectWriter.cpp
    HEADERS COFFTypes.h COFFWriter.h ObjectWriter.h
    DEPENDS machine unwind utils
)
