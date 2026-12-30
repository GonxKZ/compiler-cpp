cpp20_add_module(diagnostics
    SOURCES DiagnosticEngine.cpp SourceManager.cpp
    HEADERS Diagnostic.h DiagnosticEngine.h SourceLocation.h SourceManager.h
    DEPENDS utils
)
