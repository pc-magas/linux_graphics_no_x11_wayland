CC      = gcc
CFLAGS  = -Wall -Wextra $(shell pkg-config --cflags libdrm)
LDLIBS  = $(shell pkg-config --libs libdrm)

TARGET  = drm_plain_bg
SRCDIR  = src
BUILDDIR = build

SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(BUILDDIR)/%.o,$(SOURCES))
DEPS    = $(OBJECTS:.o=.d)

all: $(TARGET)

# Link all objects (main.c is just one of them, since it holds main())
$(TARGET): $(OBJECTS)
	$(CC) -o $@ $^ $(LDLIBS)

# Compile each .c to a .o; -MMD -MP generates header dependency files
$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILDDIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILDDIR) $(TARGET)

-include $(DEPS)

.PHONY: all clean run