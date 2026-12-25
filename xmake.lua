set_project("engine")
set_xmakever("2.9.8")
set_languages("c99", "cxx17")
set_allowedplats("windows", "linux")
set_allowedarchs("windows|x64", "linux|x86_64")
set_allowedmodes("debug", "releasedbg", "release")
set_defaultmode("releasedbg")
add_rules("mode.debug", "mode.release", "mode.releasedbg")
set_rundir("$(projectdir)")

-- The bundled CPython and PhysX binaries use the release runtime.
if is_plat("windows") then
    set_runtimes("MD")
    add_cxflags("/utf-8")
    set_policy("package.precompiled", false)
end

includes("xmake/dependencies.lua")

target("engine-core")
    set_kind("static")
    add_files("src/ecs/*.cpp", "src/pybind/*.cpp", "src/render/*.cpp")
    add_headerfiles("src/(**.h)")
    add_includedirs("src", {public = true})
    add_packages("glm", "engine-python", "engine-physx", {public = true})
    add_packages("assimp", "glfw", "glad", "imgui", "stb")
    add_defines("GLM_ENABLE_EXPERIMENTAL", {public = true})
    if is_plat("windows") then
        add_rules("engine.runtime")
    end

target("engine")
    set_kind("binary")
    add_files("src/main.cpp")
    add_deps("engine-core")

target("engine-smoke")
    set_kind("binary")
    set_default(false)
    add_files("tests/smoke.cpp")
    add_deps("engine-core")
    add_packages("assimp", "stb")
    add_tests("runtime")
