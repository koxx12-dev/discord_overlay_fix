# Build and install helpers for discord_overlay_fix.

build_dir := "build"
lib := "libdiscord_overlay_fix.so"

# Where `just install` copies the library.
# Override before the recipe: just dest=/usr/local/lib/libdiscord_overlay_fix.so install
dest := home_directory() / ".local" / "lib" / lib

# Default recipe: build the library
default: build

# Compile the library
build:
    @if [ ! -f "{{ build_dir }}/build.ninja" ]; then \
        meson setup "{{ build_dir }}"; \
    fi
    ninja -C "{{ build_dir }}"

# Copy the built library to the install destination
install: build
    install -Dm755 "{{ build_dir }}/{{ lib }}" "{{ dest }}"
    @echo "Installed: {{ dest }}"

# Remove the installed copy
uninstall:
    rm -f "{{ dest }}"
    @echo "Removed: {{ dest }}"

# Remove build files
clean:
    rm -rf "{{ build_dir }}"
