CC_FLAGS += -Wno-format -Wno-strict-aliasing
CC_FLAGS := ${CC_FLAGS:S/-pedantic$//g}
