# Only on Linux, where the CI installs them. On Windows, the tests of the driver link and run
# an object with the tools of Visual Studio.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    cpp20_find_tool(LLVM_READOBJ llvm-readobj-21 llvm-readobj)
    cpp20_find_tool(LLVM_DLLTOOL llvm-dlltool-21 llvm-dlltool)
    cpp20_find_tool(LLD_LINK lld-link-21 lld-link)
    set(with_tools test_with_llvm.cpp TOOLS LLVM_READOBJ LLVM_DLLTOOL LLD_LINK)
else()
    cpp20_register_sources(test_with_llvm.cpp)
endif()
cpp20_add_test(coff
    DEPENDS coff
    SOURCES test_coff_writer.cpp test_object_writer.cpp ${with_tools}
)
