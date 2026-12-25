package("engine-physx")
    set_description("Bundled PhysX 4.1.2")
    on_fetch(function (package)
        local root = path.join(os.projectdir(), "3rd")
        return {
            includedirs = {path.join(root, "physx/include"), path.join(root, "physx/pxshared/include")},
            linkdirs = {path.join(root, "lib/compile")},
            links = package:is_plat("windows") and {
                "PhysX_64", "PhysXFoundation_64", "PhysXPvdSDK_static_64", "PhysXExtensions_static_64"
            } or {"physx"},
            -- PhysX headers require exactly one of _DEBUG and NDEBUG.
            defines = {"NDEBUG"}
        }
    end)
