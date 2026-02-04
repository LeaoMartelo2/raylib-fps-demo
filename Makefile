.PHONY: clear clean 

# compilers
CC              := clang++
WCC             := x86_64-w64-mingw32-g++

# layout
SRCDIR          := src
OBJDIR          := build/posix
WINOBJDIR       := build/win32
#BINDIR	        := .

# sources

SRC             := $(wildcard $(SRCDIR)/*.cpp)
OBJ             := $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(SRC))
WINOBJ          := $(patsubst $(SRCDIR)/%.cpp, $(WINOBJDIR)/%.o, $(SRC))
DEPS            := $(OBJ:.o=.d)
WINDEPS         := $(WINOBJ:.o=.d)


# flags
DISABLED_WARNINGS       := -Wno-missing-field-initializers -Wno-format-overflow -Wno-missing-braces -Wno-macro-redefined
CXX_FLAGS               := -std=c++20 -Wall -Wextra $(DISABLED_WARNINGS) -pedantic
CLANG_CONFIG            := -fdiagnostics-color=always -fdiagnostics-format=vi

# dependency
DEPFLAGS                := -MMD -MP

# linker flags
POSIX_LDFLAGS           := -lm -L ./raylib/linux/ -lraylib -lGL -lpthread -ldl -lrt -lX11
WINDOWS_LDFLAGS	        := -lm -L ./raylib/windows/ -lraylib -lgdi32 -lwinmm -lopengl32 -static -mwindows

all: demo


# binaries

demo: $(OBJ)
	$(CC) $^ $(CXX_FLAGS) $(POSIX_LDFLAGS) -o demo

win: demo.exe

demo.exe: $(WINOBJ)
	$(WCC) $^ $(CXX_FLAGS) $(WINDOWS_LDFLAGS) -o demo.exe


# posix compile rule
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp 
	@mkdir -p $(OBJDIR)

	@printf "\033[1m%s -> %s\033[0m\n" "$<" "$@"

	$(CC) $(CXX_FLAGS) $(DEPFLAGS) $(CLANG_CONFIG) -MF $(@:.o=.d) -c \
	$< -o $@ \


# win32 compile rule
$(WINOBJDIR)/%.o: $(SRCDIR)/%.cpp 
	@mkdir -p $(WINOBJDIR)

	@printf "\033[1m%s -> %s\033[0m\n" "$<" "$@"

	$(WCC) $(CXX_FLAGS) -ggdb $(DEPFLAGS) -MF $(@:.o=.d) -c \
	$< -o $@ \

# include dep files if present, ignore if missing
-include $(DEPS)
-include $(WINDEPS)


clear:
	@rm -rf $(OBJDIR)/*.o $(WINOBJDIR)/*.o $(OBJDIR)/*.d $(WINOBJDIR)/*.d demo demo.exe

clean: clear


