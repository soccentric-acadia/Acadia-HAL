add_executable(test_registry_parity main.cpp)
target_link_libraries(test_registry_parity PRIVATE hal_protos_server)
target_include_directories(test_registry_parity PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/protos)
target_compile_definitions(test_registry_parity PRIVATE
    MODULES_YAML_PATH="${CMAKE_SOURCE_DIR}/protos/registry/modules.yaml")
add_test(NAME test_registry_parity COMMAND test_registry_parity)
set_tests_properties(test_registry_parity PROPERTIES TIMEOUT 60 LABELS "host")
install(TARGETS test_registry_parity RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
