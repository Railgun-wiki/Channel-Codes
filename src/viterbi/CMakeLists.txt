add_library(cc_viterbi STATIC viterbi.cpp)
target_link_libraries(cc_viterbi PUBLIC cc_headers)
target_compile_features(cc_viterbi PRIVATE cxx_std_17)
