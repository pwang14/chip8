load("@buildifier_prebuilt//:rules.bzl", "buildifier")
load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_library")

buildifier(
    name = "buildifier",
    lint_mode = "fix",
    mode = "fix",
)

cc_library(
    name = "engine",
    srcs = [
        "engine.cpp",
        "timers.cpp",
    ],
    hdrs = [
        "engine.h",
        "fonts.h",
        "timers.h",
    ],
    deps = [
        ":io",
        "@fmt",
    ],
)

cc_library(
    name = "io",
    srcs = ["io.cpp"],
    hdrs = ["io.h"],
    deps = [
        "@sdl3",
    ],
)

cc_binary(
    name = "chip8",
    srcs = ["main.cpp"],
    copts = [
        "-std=c++20",
        "-Wall",
        "-Werror",
    ],
    deps = [
        ":engine",
        ":io",
        "@com_github_gflags_gflags//:gflags",
        "@fmt",
    ],
)

cc_binary(
    name = "benchmark",
    srcs = ["benchmark.cpp"],
    copts = [
        "-std=c++20",
        "-Wall",
        "-Werror",
    ],
    deps = [
    ],
)
