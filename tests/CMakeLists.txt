add_executable(wms_tests
    test_state_machine.cpp
    test_config_manager.cpp
    test_event_manager.cpp
)

target_include_directories(wms_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(wms_tests PRIVATE wms_app wms_services wms_core wms_hal wms_drivers wms_utils)

add_test(NAME WmsUnitTests COMMAND wms_tests)
