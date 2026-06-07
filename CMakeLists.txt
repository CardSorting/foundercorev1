cmake_minimum_required(VERSION 3.16)
project(AIRacePilot CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib REQUIRED)

set(SOURCES
    src/main.cpp
    src/core/App.cpp
    src/core/SceneDirector.cpp
    src/core/StoryState.cpp
    src/core/CompositionGuard.cpp
    src/core/BeatTimeline.cpp
    src/core/VisualEvent.cpp
    src/core/TransitionEffect.cpp
    src/render/PixelCanvas.cpp
    src/render/CameraRig.cpp
    src/render/CRTOverlay.cpp
    src/render/ResolutionManager.cpp
    src/render/TextOverlayRenderer.cpp
    src/render/SpriteMuseum.cpp
    src/systems/FrameExporter.cpp
    src/systems/PrimitiveIcon.cpp
    src/systems/AnimatedNode.cpp
    src/systems/AnimatedEdge.cpp
    src/systems/Timeline.cpp
    src/systems/Placard.cpp
    src/systems/CivilizationOS.cpp
    src/systems/MachineLife.cpp
    src/scenes/SceneColdOpen.cpp
    src/scenes/SceneRewind.cpp
    src/scenes/SceneBeforeAIRace.cpp
    src/scenes/SceneOpenAIAppears.cpp
    src/scenes/SceneTheMission.cpp
    src/scenes/SceneComputeChanges.cpp
    src/scenes/SceneMicrosoftPartnership.cpp
    src/scenes/SceneChatGPTLaunch.cpp
    src/scenes/SceneIndustryReacts.cpp
    src/scenes/SceneAIRaceBegins.cpp
)

add_executable(airace_pilot ${SOURCES})
target_include_directories(airace_pilot PRIVATE src)
target_link_libraries(airace_pilot PRIVATE raylib)

if(APPLE)
    target_link_libraries(airace_pilot PRIVATE "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
endif()
