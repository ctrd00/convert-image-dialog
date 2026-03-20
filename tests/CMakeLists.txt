find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(ConversionTest
    ConversionTest.cpp
    ../src/ImageConverter.cpp
)

target_compile_definitions(ConversionTest PRIVATE
    TEST_IMAGES_DIR="${CMAKE_CURRENT_SOURCE_DIR}/images"
)

target_link_libraries(ConversionTest PRIVATE
    Qt6::Core
    Qt6::Test
    PkgConfig::Magick++
)

add_test(NAME ConversionTest COMMAND ConversionTest)
