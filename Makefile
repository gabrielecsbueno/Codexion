# ************************************************************************** #
#                          Variable names                                    #
# ************************************************************************** #

# Executable name
NAME = codexion

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I inc

# Directories
SRCS_DIR = src
OBJS_DIR = objs

# Header files
HEADER = inc/codexion.h

# Explicit list of all .c files
SRCS	= 	$(SRCS_DIR)/core/main.c \
            $(SRCS_DIR)/core/parse.c \
            $(SRCS_DIR)/core/time_utils.c \
            $(SRCS_DIR)/core/init.c \
            $(SRCS_DIR)/core/state.c \
            $(SRCS_DIR)/core/coder_state.c \
            $(SRCS_DIR)/threads/log.c \
            $(SRCS_DIR)/threads/routine.c \
            $(SRCS_DIR)/threads/monitor.c \
            $(SRCS_DIR)/heap/heap.c \
            $(SRCS_DIR)/heap/heap_ops.c \
            $(SRCS_DIR)/heap/heap_sift.c \
            $(SRCS_DIR)/heap/cmp.c \
            $(SRCS_DIR)/sync/dongle.c \
            $(SRCS_DIR)/sync/dongle_ops.c \
            $(SRCS_DIR)/sync/cleanup.c

# Converts the path of .c files to .o files within the obj/ folder
OBJS	=	$(SRCS:$(SRCS_DIR)/%.c=$(OBJS_DIR)/%.o)


# ************************************************************************** #
#                          Main rules                                        #
# ************************************************************************** #

# Main rule
all: $(NAME)

# Rule for compiling each .c file into a .o file (automatically creates a subfolder inside objs/)
$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.c $(HEADER)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Rule for generating the final executable
$(NAME): $(OBJS) Makefile
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

# ************************************************************************** #
#                          Other rules                                       #
# ************************************************************************** #

clean:
	rm -rf $(OBJS_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re