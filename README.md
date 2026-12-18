

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://shieldcn.dev/header/grid.svg?title=discord_overlay_fix&subtitle=An+LD_PRELOAD+shim+that+fixes+Discord%27s+Wayland+overlay&logo=wayland&theme=violet&mode=dark" />
    <img alt="discord_overlay_fix" src="https://shieldcn.dev/header/grid.svg?title=discord_overlay_fix&subtitle=An+LD_PRELOAD+shim+that+fixes+Discord%27s+Wayland+overlay&logo=wayland&theme=violet&mode=light" />
  </picture>
</p>

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://shieldcn.dev/badge/made%20by-gemini%204%20neon.svg?variant=branded&theme=violet&logo=googlegemini&animate=glow&mode=dark" />
    <img alt="made by gemini 4 neon" src="https://shieldcn.dev/badge/made%20by-gemini%204%20neon.svg?variant=branded&theme=violet&logo=googlegemini&animate=glow&mode=light" />
  </picture>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://shieldcn.dev/badge/works%20on%20my%20machine.svg?variant=secondary&theme=green&logo=linux&mode=dark" />
    <img alt="works on my machine" src="https://shieldcn.dev/badge/works%20on%20my%20machine.svg?variant=secondary&theme=green&logo=linux&mode=light" />
  </picture>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://shieldcn.dev/badge/ld_preload.svg?variant=secondary&logo=linux&mode=dark" />
    <img alt="LD_PRELOAD" src="https://shieldcn.dev/badge/ld_preload.svg?variant=secondary&logo=linux&mode=light" />
  </picture>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://shieldcn.dev/badge/wayland%20overlay.svg?variant=secondary&logo=wayland&mode=dark" />
    <img alt="Wayland overlay" src="https://shieldcn.dev/badge/wayland%20overlay.svg?variant=secondary&logo=wayland&mode=light" />
  </picture>
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://shieldcn.dev/badge/built%20with-meson.svg?variant=secondary&mode=dark" />
    <img alt="built with Meson" src="https://shieldcn.dev/badge/built%20with-meson.svg?variant=secondary&mode=light" />
  </picture>
</p>

Discord's overlay on Wayland creates a layer surface that can reserve screen space and push other windows around or be offset itself. This is a small `LD_PRELOAD` shim that forces that surface's exclusive zone to `-1` so it leaves the rest of your layout alone.

## Building

You'll need a C compiler, `meson`, `ninja`, `just`, and the `wayland-client` headers.

```sh
git clone https://github.com/koxx12-dev/discord_overlay_fix.git
cd discord_overlay_fix
just build
```

The library ends up at `build/libdiscord_overlay_fix.so`.

## Installing

```sh
just install
```

That copies the `.so` to `~/.local/lib/libdiscord_overlay_fix.so`. To install it somewhere else, pass `dest` before the recipe:

```sh
just dest=/usr/local/lib/libdiscord_overlay_fix.so install
```

`just uninstall` deletes the installed copy, and `just clean` removes the build directory.

## Usage

Quit Discord fully, then start it with the library preloaded:

```sh
LD_PRELOAD="$HOME/.local/lib/libdiscord_overlay_fix.so" discord
```

There's no log output. If it's working, the overlay just won't reserve screen space or move windows around anymore.

## How it works

The shim hooks `wl_proxy_marshal_flags` (it unpacks the variadic arguments and forwards them to `wl_proxy_marshal_array_flags`) and `wl_proxy_marshal_array_flags` itself.

In the marshal hook, every `set_exclusive_zone` call (opcode 2) on a `zwlr_layer_surface_v1` is rewritten to pass `-1`. It also injects a `set_exclusive_zone(-1)` right after `zwlr_layer_shell_v1::get_layer_surface` creates a surface with the `discord-overlay` namespace. Everything else is passed through untouched.

## Notes

- If nothing changes, make sure the shim actually made it into the Discord process: `grep libdiscord_overlay_fix /proc/$(pidof discord)/maps`. Also check that no old Discord instance was still running when you launched it.