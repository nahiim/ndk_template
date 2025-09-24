if(NOT TARGET junit-gtest::junit-gtest)
add_library(junit-gtest::junit-gtest STATIC IMPORTED)
set_target_properties(junit-gtest::junit-gtest PROPERTIES
    IMPORTED_LOCATION "C:/Users/User/.gradle/caches/transforms-3/ae1c7f3a559289e657491e23b34f1677/transformed/jetified-junit-gtest-1.0.0-alpha01/prefab/modules/junit-gtest/libs/android.armeabi-v7a/libjunit-gtest.a"
    INTERFACE_LINK_LIBRARIES "-uJava_androidx_test_ext_junitgtest_GtestRunner_initialize;-uJava_androidx_test_ext_junitgtest_GtestRunner_run;-uJava_androidx_test_ext_junitgtest_GtestRunner_addTest"
)
endif()

