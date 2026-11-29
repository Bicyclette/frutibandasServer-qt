cmake_minimum_required(VERSION 3.16)

project(server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Network
    WebSockets
    Sql
)

pkg_check_modules(SODIUM REQUIRED IMPORTED_TARGET libsodium)

add_executable(${PROJECT_NAME}
    main.cpp
    Server.h
    Server.cpp
    FrutibandasBDD.h
    FrutibandasBDD.cpp
    PasswordManager.h
    Player.h
    Board.h
    Board.cpp
    Game.h
    Game.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Network
    Qt6::WebSockets
    Qt6::Sql
    PkgConfig::SODIUM
)

