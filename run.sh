#!/bin/bash
g++ ./src/main.cpp \
    \./src/utils/file_utils.cpp \
    \./src/utils/data_utills.cpp \
    \./src/utils/stotime_t.cpp \
    \./src/utils/string_utils.cpp \
    \./src/ui/handlers/add_order.cpp \
    \./src/ui/show_menu.cpp \
    \./src/ui/input.cpp \
    \-o./build/order_tracker && ./build/order_tracker.exe
