package("engine-python")
    set_description("Bundled CPython 3.9.7 for embedding")
    on_fetch(function (package)
        local root = path.join(os.projectdir(), "3rd")
        local windows = package:is_plat("windows")
        return {
            includedirs = {path.join(root, "python/Include"),
                           path.join(root, "python", windows and "PC" or "Linux")},
            linkdirs = {path.join(root, "lib/compile")},
            links = {windows and "python39" or "python3"},
            syslinks = not windows and {"dl", "pthread", "util"} or nil,
            ldflags = not windows and {"-rdynamic"} or nil
        }
    end)
