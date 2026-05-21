#define K_DISABLE_COPY(Class)                                                                       \
        Class(const Class&) = delete;                                                               \
        Class& operator=(const Class&) = delete;

#define REGISTER_GAME(x)                                                                            \
        Uptr<Klein::Sandbox> Klein::CreateSandbox() { return std::make_unique<x>(); }

#define GAME_BEGIN(name) class name : public Klein::Sandbox {
#define GAME_END };

#define K_CHECK_NULLPTR(ptr)                                                                        \
    if (ptr == nullptr) return;

#define K_TOSTRING(x) #x
#define TO_STRING(x) static_cast<std::string>(x)
#define K_CONCAT(a,b) a##b

#define K_MIN(a, b) ((a) < (b) ? (a) : (b))
#define K_MAX(a, b) ((a) > (b) ? (a) : (b))
#define K_CLAMP(value, min, max) K_MAX(min, K_MIN(value, max))

#define UNUSED [[maybe_unused]]

// Color Operations
//
#define K_256_RGBA(r, g, b, a) (r) / 255.0f, (g) / 255.0f, (b) / 255.0f, (a) / 255.0f
#define K_256_RGB(r, g, b) (r) / 255.0f, (g) / 255.0f, (b) / 255.0f, 1.0f

#define K_HEX_RGBA(hex) \
    ((float)((hex >> 24) & 0xFF) / 255.0f), \
    ((float)((hex >> 16) & 0xFF) / 255.0f), \
    ((float)((hex >> 8)  & 0xFF) / 255.0f), \
    ((float)((hex)       & 0xFF) / 255.0f)

#define K_HEX_RGB(hex) \
    ((float)((hex >> 16) & 0xFF) / 255.0f), \
    ((float)((hex >> 8)  & 0xFF) / 255.0f), \
    ((float)((hex)       & 0xFF) / 255.0f), \
    1.0f
//
