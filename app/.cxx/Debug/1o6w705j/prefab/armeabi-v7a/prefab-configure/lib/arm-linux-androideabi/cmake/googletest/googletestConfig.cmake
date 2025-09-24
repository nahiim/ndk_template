if(NOT TARGET googletest::gmock)
add_library(googletest::gmock STATIC IMPORTED)
set_target_properties(googletest::gmock PROPERTIES
    IMPORTED_LOCATION "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gmock/libs/android.armeabi-v7a/libgmock.a"
    INTERFACE_INCLUDE_DIRECTORIES "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gmock/include"
    INTERFACE_LINK_LIBRARIES ""
)
endif()

if(NOT TARGET googletest::gmock_main)
add_library(googletest::gmock_main STATIC IMPORTED)
set_target_properties(googletest::gmock_main PROPERTIES
    IMPORTED_LOCATION "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gmock_main/libs/android.armeabi-v7a/libgmock_main.a"
    INTERFACE_INCLUDE_DIRECTORIES "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gmock_main/include"
    INTERFACE_LINK_LIBRARIES ""
)
endif()

if(NOT TARGET googletest::gtest)
add_library(googletest::gtest STATIC IMPORTED)
set_target_properties(googletest::gtest PROPERTIES
    IMPORTED_LOCATION "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gtest/libs/android.armeabi-v7a/libgtest.a"
    INTERFACE_INCLUDE_DIRECTORIES "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gtest/include"
    INTERFACE_LINK_LIBRARIES ""
)
endif()

if(NOT TARGET googletest::gtest_main)
add_library(googletest::gtest_main STATIC IMPORTED)
set_target_properties(googletest::gtest_main PROPERTIES
    IMPORTED_LOCATION "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gtest_main/libs/android.armeabi-v7a/libgtest_main.a"
    INTERFACE_INCLUDE_DIRECTORIES "C:/Users/User/.gradle/caches/transforms-3/1579034b7f9b8b64d8c3a5104fb2855c/transformed/jetified-googletest-1.11.0-beta-1/prefab/modules/gtest_main/include"
    INTERFACE_LINK_LIBRARIES ""
)
endif()

