add_library(cc_channel STATIC channel.cpp)
target_link_libraries(cc_channel PUBLIC cc_headers)
target_compile_features(cc_channel PRIVATE cxx_std_17)
