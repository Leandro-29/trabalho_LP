cmake_minimum_required(VERSION 4.3)
project(trabalho_grupo C)

set(CMAKE_C_STANDARD 99)

add_executable(trabalho_grupo main.c
        types.c
        types.h
        utils.c
        utils.h
        ges_gym.c
        ges_gym.h
        files.c
        files.h

)
