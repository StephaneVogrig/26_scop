# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: svogrig <svogrig@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/11 17:48:44 by svogrig           #+#    #+#              #
#    Updated: 2026/12/22 23:12:03 by svogrig          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

MAKEFLAGS		+=	--no-print-directory

GREEN			:=	\033[32m
BOLD_GREEN		:=	\033[1;32m
RED				:=	\033[31m
YELLOW			:=	\033[33m
NC				:=	\033[0m

NAME			:=	scop
NAME_DEBUG		:=	scopdbg

# sources ---------------------------------------------------------------------#

DIR_SRC			:=	src

# Two level depth maximum for this project
SRC				:=  $(wildcard $(DIR_SRC)/*.cpp $(DIR_SRC)/*/*.cpp)

DIR_BUILD		:=	.build
DIR_TMP			:=	$(DIR_BUILD)/tmp

# dependencies ----------------------------------------------------------------#

DEPS_X11		:=	X11/Xlib.h \
					X11/extensions/Xrandr.h \
					X11/extensions/Xinerama.h \
					X11/Xcursor/Xcursor.h \
					X11/extensions/XInput2.h \
					X11/extensions/shape.h

DEPS_GL			:=	GL/glcorearb.h

# libraries -------------------------------------------------------------------#

DIR_LIBS		:=	libs
DIR_LIB			:=	$(DIR_LIBS)/lib
DIR_LIBS_INC	:=	$(DIR_LIBS)/include

GLFW_VER		:=  3.4
GLFW_LIB		:=	$(DIR_LIB)/libglfw3.a
GLFW_DIR_TMP	:=	$(DIR_TMP)/glfw

CMAKE_VER   	:= 3.31.6
CMAKE_DIR		:=	$(DIR_LIBS)/cmake
CMAKE_DIR_TMP	:=	$(DIR_TMP)/cmake
CMAKE_LOCAL		:=  $(CMAKE_DIR)/bin/cmake
CMAKE_SYS   	:=	$(shell command -v cmake 2>/dev/null)
CMAKE       	:=	$(if $(CMAKE_SYS),$(CMAKE_SYS),$(CMAKE_LOCAL))
CMAKE_DEP		:=	$(if $(CMAKE_SYS),, $(CMAKE_LOCAL))

LDLIBS			:=	$(GLFW_LIB) -lGL -ldl -lpthread -lX11

# includes --------------------------------------------------------------------#

DIR_INC			:=	include
CPPFLAGS		:=	-I$(DIR_INC) -I$(DIR_LIBS_INC)

DEP_FLAGS		:=	-MMD -MP

# objects ---------------------------------------------------------------------#

DIR_OBJ_REL		:=	$(DIR_BUILD)/release
DIR_OBJ_DBG		:=	$(DIR_BUILD)/debug

OBJ_REL			:= $(patsubst $(DIR_SRC)/%.cpp,$(DIR_OBJ_REL)/%.o,$(SRC))
OBJ_DBG			:= $(patsubst $(DIR_SRC)/%.cpp,$(DIR_OBJ_DBG)/%.o,$(SRC))

DEPS			:=	$(OBJ_REL:.o=.d) $(OBJ_DBG:.o=.d)

# compilation -----------------------------------------------------------------#

CXX 			:= 	c++
CXXFLAGS		:= 	-Wall -Werror -Wextra -std=c++17
RELEASE_FLAG	:=	-O2
DEBUGFLAGS		:=  -g -O0

#------------------------------------------------------------------------------#
# rules                                                                        #
#------------------------------------------------------------------------------#

.PHONY:	all
all: $(NAME)

.PHONY:	clean
clean:
	@if [ -d "$(DIR_BUILD)" ]; then \
		rm -rf "$(DIR_BUILD)"; \
		printf "Cleaned : $(DIR_BUILD)\n"; \
	fi

.PHONY: clean_libs
clean_libs:
	@if [ -d "$(DIR_LIBS)" ]; then \
		rm -rf "$(DIR_LIBS)"; \
		printf "Cleaned : $(DIR_LIBS)\n"; \
	fi

.PHONY:	fclean
fclean: clean
	@if [ -f "$(NAME)" ]; then \
		rm -f "$(NAME)"; \
		printf "Cleaned : $(NAME)\n"; \
	fi; \
	if [ -f "$(NAME_DEBUG)" ]; then \
		rm -f "$(NAME_DEBUG)"; \
		printf "Cleaned : $(NAME_DEBUG)\n"; \
	fi

.PHONY:	re
re: fclean
	@$(MAKE) all

.PHONY:	run
run: $(NAME)
	@./"$(NAME)"

.PHONY: debug
debug: $(NAME_DEBUG)


.PHONY: deps_check
deps_check:
	@ko=0; \
	ok()   { printf "%b[  OK  ]%b " "$(GREEN)" "$(NC)"; }; \
	need() { printf "%b[ NEED ]%b " "$(RED)" "$(NC)"; ko=1; }; \
	miss() { printf "%b[ MISS ]%b " "$(YELLOW)" "$(NC)"; }; \
	cxx()    { $(CXX) -x c++ - "$$@" >/dev/null 2>&1; }; \
	\
	for h in $(DEPS_X11) $(DEPS_GL); do \
		echo "#include <$$h>" | cxx -E && ok || need; echo "header $$h"; \
	done; \
	echo 'int main(){}' | cxx -std=c++17 -o /dev/null && ok || need; \
		echo "C++17 compiler"; \
	echo 'int main(void){return 0;}' | $(CC) -std=c99 -x c - -o /dev/null >/dev/null 2>&1 && ok || need; \
		echo "C99 compiler"; \
	echo 'int main(){}' | cxx -lGL -o /dev/null && ok || need; \
		echo "library libGL"; \
	command -v curl >/dev/null 2>&1 && ok || need; \
		echo "curl"; \
	command -v tar >/dev/null 2>&1 && ok || need; \
		echo "tar"; \
	test -f "$(DIR_LIBS_INC)/GLFW/glfw3.h" && ok || miss; \
		echo "header GLFW local"; \
	test -f "$(GLFW_LIB)" && ok || miss; \
		echo "library GLFW local"; \
	\
	exit $$ko

define check_env
	finish() { \
		printf "%bMissing : %b %s\n" "$(RED)" "$(NC)" "$$1"; \
		printf "    run 'make deps_check' to see all missing dependencies."; exit 1;\
	}; \
	cxx()    { $(CXX) -x c++ - "$$@" >/dev/null 2>&1; }; \
	for h in $(DEPS_X11) $(DEPS_GL); do \
		echo "#include <$$h>" | cxx -E || finish "header $$h"; \
	done; \
	echo 'int main(){}' | cxx -std=c++17 -o /dev/null || finish  "C++17 compiler"; \
	echo 'int main(void){return 0;}' | $(CC) -std=c99 -x c - -o /dev/null >/dev/null 2>&1 || finish "C99 compiler"; \
	echo 'int main(){}' | cxx -lGL -o /dev/null || finish  "library libGL"; \
	command -v curl >/dev/null 2>&1 || finish "curl"; \
	command -v tar  >/dev/null 2>&1 || finish "tar";
endef

$(CMAKE_LOCAL):
	@$(check_env)
	@mkdir -p "$(CMAKE_DIR)" "$(CMAKE_DIR_TMP)"
	@curl -fsSL -o "$(CMAKE_DIR_TMP)/cmake.tar.gz" \
		"https://github.com/Kitware/CMake/releases/download/v$(CMAKE_VER)/cmake-$(CMAKE_VER)-linux-x86_64.tar.gz"
	@tar -xzf "$(CMAKE_DIR_TMP)/cmake.tar.gz" -C "$(CMAKE_DIR)" --strip-components=1
	@rm -rf "$(CMAKE_DIR_TMP)"
	@test -x "$(CMAKE_LOCAL)"
	@printf "$(GREEN)done$(NC)\n"


$(GLFW_LIB): | $(CMAKE_DEP)
	@$(check_env)
	@mkdir -p "$(GLFW_DIR_TMP)"/src
	@printf "downloading glfw ... "
	@curl -fsSL -o "$(GLFW_DIR_TMP)/glfw.tar.gz" \
		"https://github.com/glfw/glfw/archive/refs/tags/$(GLFW_VER).tar.gz"
	@printf "$(GREEN)done$(NC)\n"
	@tar -xzf "$(GLFW_DIR_TMP)/glfw.tar.gz" -C "$(GLFW_DIR_TMP)/src"
	@printf "Compiling glfw ... "
	@"$(CMAKE)" -S "$(GLFW_DIR_TMP)/src/glfw-$(GLFW_VER)" -B "$(GLFW_DIR_TMP)/build" \
		-DCMAKE_INSTALL_PREFIX="$(GLFW_DIR_TMP)/install" \
		-DCMAKE_INSTALL_LIBDIR=lib \
		-DCMAKE_BUILD_TYPE=Release \
		-DCMAKE_C_COMPILER="$(CC)" \
		-DGLFW_BUILD_SHARED_LIBS=OFF \
		-DGLFW_BUILD_WAYLAND=OFF \
		-DGLFW_BUILD_DOCS=OFF \
		-DGLFW_BUILD_TESTS=OFF \
		-DGLFW_BUILD_EXAMPLES=OFF
	@"$(CMAKE)" --build "$(GLFW_DIR_TMP)/build"
	@"$(CMAKE)" --install "$(GLFW_DIR_TMP)/build"
	@printf "$(GREEN)done$(NC)\n"
	@mkdir -p "$(DIR_LIB)" "$(DIR_LIBS_INC)"
	@cp -r "$(GLFW_DIR_TMP)/install/include/GLFW" "$(DIR_LIBS_INC)/"
	@cp "$(GLFW_DIR_TMP)/install/lib/libglfw3.a" "$(DIR_LIB)/"
	@rm -rf "$(GLFW_DIR_TMP)"

.PHONY: deps_install
deps_install: $(CMAKE_DEP) $(GLFW_LIB)

#------------------------------------------------------------------------------#
# compilation                                                                  #
#------------------------------------------------------------------------------#

$(DIR_OBJ_REL)/%.o: $(DIR_SRC)/%.cpp | $(GLFW_LIB)
	@mkdir -p $(@D)
	@printf "Compiling : %s ... " $@
	@$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(RELEASE_FLAG) $(DEP_FLAGS) -o $@ -c $<
	@printf "$(GREEN)done$(NC)\n"

$(DIR_OBJ_DBG)/%.o: $(DIR_SRC)/%.cpp | $(GLFW_LIB)
	@mkdir -p $(@D)
	@printf "Compiling (debug) : %s ... " $@
	@$(CXX)  $(CPPFLAGS) $(CXXFLAGS) $(DEBUGFLAGS) $(DEP_FLAGS) -o $@ -c $<
	@printf "$(GREEN)done$(NC)\n"

#------------------------------------------------------------------------------#
# linkage                                                                      #
#------------------------------------------------------------------------------#

$(NAME): $(GLFW_LIB) $(OBJ_REL)
	@printf "Creating : %s ... " $@
	@$(CXX) $(LDFLAGS) $(RELEASE_FLAG) $(OBJ_REL) $(LDLIBS) -o $@
	@printf "$(BOLD_GREEN)done$(NC)\n"

$(NAME_DEBUG): $(GLFW_LIB) $(OBJ_DBG)
	@printf "Creating : %s ... " $@
	@$(CXX) $(LDFLAGS) $(DEBUGFLAGS) $(OBJ_DBG) $(LDLIBS) -o $@
	@printf "$(BOLD_GREEN)done$(NC)\n"

#------------------------------------------------------------------------------#
# specifications                                                               #
#------------------------------------------------------------------------------#

-include $(DEPS)
