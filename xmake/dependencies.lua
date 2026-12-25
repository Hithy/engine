add_requires("glfw 3.4", "glm 1.0.1", "stb 2025.03.14")
add_requires("glad v0.1.36", {configs = {api = "gl=4.3", profile = "core"}})
add_requires("imgui v1.85", {configs = {glfw = true, opengl3 = true}})
add_requires("assimp v5.4.3", {configs = {no_export = true}})

includes("packages/python", "packages/physx")
add_requires("engine-python", "engine-physx")

-- Both binaries share the core library's output directory.
rule("engine.runtime")
    after_build(function (target)
        local runtime = path.join(os.projectdir(), "3rd/lib/runtime/windows")
        for _, dll in ipairs({"python39", "PhysX_64", "PhysXCommon_64", "PhysXFoundation_64",
                              "vcruntime140", "vcruntime140_1"}) do
            os.cp(path.join(runtime, dll .. ".dll"), target:targetdir(), {copy_if_different = true})
        end
    end)
