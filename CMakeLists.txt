cmake_minimum_required(VERSION 3.10)
project(HelpDeskTicketManager C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(helpdesk src/main.c src/ticket_queue.c)

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(helpdesk PRIVATE -Wall -Wextra -pedantic)
endif ()
