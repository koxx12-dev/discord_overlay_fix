#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include <wayland-client-core.h>

#define WL_CLOSURE_MAX_ARGS 20

typedef struct wl_proxy *(*marshal_array_flags_fn)(struct wl_proxy *, uint32_t,
                                                   const struct wl_interface *,
                                                   uint32_t, uint32_t,
                                                   union wl_argument *);

static marshal_array_flags_fn real_marshal_array_flags;

static void __attribute__((constructor)) init_shim(void) {
  real_marshal_array_flags =
      (marshal_array_flags_fn)dlsym(RTLD_NEXT, "wl_proxy_marshal_array_flags");
}

struct wl_proxy *
wl_proxy_marshal_array_flags(struct wl_proxy *proxy, uint32_t opcode,
                             const struct wl_interface *interface,
                             uint32_t version, uint32_t flags,
                             union wl_argument *args) {
  if (!real_marshal_array_flags)
    init_shim();
  if (!proxy || !real_marshal_array_flags)
    return NULL;

  const char *cls = wl_proxy_get_class(proxy);

  /* Guard against Discord explicitly calling set_exclusive_zone(0) */
  if (cls && strcmp(cls, "zwlr_layer_surface_v1") == 0 && opcode == 2) {
    union wl_argument ez = {.i = -1};
    return real_marshal_array_flags(proxy, opcode, interface, version, flags,
                                    &ez);
  }

  struct wl_proxy *ret =
      real_marshal_array_flags(proxy, opcode, interface, version, flags, args);

  /* Inject set_exclusive_zone(-1) immediately after discord-overlay creation */
  if (ret && cls && strcmp(cls, "zwlr_layer_shell_v1") == 0 && opcode == 0 &&
      args && args[4].s && strcmp(args[4].s, "discord-overlay") == 0) {
    union wl_argument ez = {.i = -1};
    real_marshal_array_flags(ret, 2, NULL, wl_proxy_get_version(ret), 0, &ez);
  }

  return ret;
}

struct wl_proxy *wl_proxy_marshal_flags(struct wl_proxy *proxy, uint32_t opcode,
                                        const struct wl_interface *interface,
                                        uint32_t version, uint32_t flags, ...) {
  if (!proxy)
    return NULL;

  const struct wl_interface *iface = *(const struct wl_interface *const *)proxy;
  union wl_argument args[WL_CLOSURE_MAX_ARGS] = {0};

  if (iface && (int)opcode < iface->method_count) {
    const char *sig = iface->methods[opcode].signature;
    va_list ap;
    va_start(ap, flags);
    for (int i = 0; sig && *sig && i < WL_CLOSURE_MAX_ARGS; sig++) {
      if (*sig == '?' || (*sig >= '0' && *sig <= '9'))
        continue;
      switch (*sig) {
      case 'i':
        args[i++].i = va_arg(ap, int32_t);
        break;
      case 'u':
        args[i++].u = va_arg(ap, uint32_t);
        break;
      case 'f':
        args[i++].f = va_arg(ap, wl_fixed_t);
        break;
      case 's':
        args[i++].s = va_arg(ap, const char *);
        break;
      case 'o':
        args[i++].o = va_arg(ap, struct wl_object *);
        break;
      case 'n':
        args[i++].n = va_arg(ap, uint32_t);
        break;
      case 'a':
        args[i++].a = va_arg(ap, struct wl_array *);
        break;
      case 'h':
        args[i++].h = va_arg(ap, int32_t);
        break;
      default:
        goto done;
      }
    }
  done:
    va_end(ap);
  }

  return wl_proxy_marshal_array_flags(proxy, opcode, interface, version, flags,
                                      args);
}
