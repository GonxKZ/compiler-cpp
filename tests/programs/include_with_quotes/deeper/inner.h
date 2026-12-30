// The path starts from this folder, not from the one of main.cpp.
#include "../outer.h"
#include "same_folder.h"

int inner_value() { return OUTER + SAME_FOLDER; }
