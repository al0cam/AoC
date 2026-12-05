CC      = gcc
CFLAGS  = -Wall -Wextra -g -fsanitize=address,undefined
SRCS    = main.c
OBJS    = $(SRCS:.c=.o)
DEPS    = $(OBJS:.o=.d)

main: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o main

# -MMD -MP: gcc writes a .d file listing the headers each .c includes,
# so editing any header triggers a rebuild without listing it here
%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

run: main
	./main

clean:
	rm -f main $(OBJS) $(DEPS)

.PHONY: run clean
