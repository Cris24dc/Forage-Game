g++ ./source/main.cpp \
    ./source/Core/Game.cpp \
    ./source/Core/MeshLoader.cpp \
    ./source/Graphics/Window.cpp \
    ./source/Graphics/Shader.cpp \
    ./source/Graphics/Mesh.cpp \
    ./source/Graphics/Texture.cpp \
    ./source/Core/Timer.cpp \
    ./source/ECS/Registry.cpp \
    ./source/Systems/RenderSystem.cpp \
    ./source/Systems/AnimationSystem.cpp \
    ./source/Systems/MovementSystem.cpp \
    ./source/Systems/ParticleSystem.cpp \
    ./source/Systems/CollisionSystem.cpp \
    ./vendor/glad.c \
    -Iinclude -lglfw -ldl -lGL -lX11 -lpthread -o main && ./main

