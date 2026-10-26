workspace "Z80"
    configurations { "Debug", "Release" }

project "Z80"
    kind "ConsoleApp"
    language "C++"
	cppdialect "C++23"
	toolset "clang"
	objdir "../bin/%{cfg.buildcfg}/obj"
    targetdir "../bin/%{cfg.buildcfg}"

    files { "../src/**.cpp", "../src/**.h" }

    filter "configurations:Debug"
        defines { "DEBUG" }
	symbols "On"
    
    filter "configurations:Release"
        defines { "RELEASE" }
	optimize "On"
