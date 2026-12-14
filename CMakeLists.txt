cmake_minimum_required(VERSION 3.21)
project(vmar_contact VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(CONTACT_BUILD_TESTS "Build Contact contract tests" ON)
option(CONTACT_ENABLE_SANITIZERS "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

add_library(vmar_contact SHARED src/contact.c)
add_library(vmar::contact ALIAS vmar_contact)
set_target_properties(vmar_contact PROPERTIES
  C_STANDARD 23
  C_STANDARD_REQUIRED YES
  C_EXTENSIONS NO
  VERSION ${PROJECT_VERSION}
  SOVERSION 0
  EXPORT_NAME contact
  INSTALL_RPATH_USE_LINK_PATH TRUE)
target_include_directories(vmar_contact
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_compile_options(vmar_contact PRIVATE
  -Wall -Wextra -Werror -Wpedantic -fno-fast-math -ffp-contract=off)
target_link_libraries(vmar_contact PRIVATE m)

if(CONTACT_ENABLE_SANITIZERS)
  if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(vmar_contact PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(vmar_contact PRIVATE -fsanitize=address,undefined)
  else()
    message(FATAL_ERROR "CONTACT_ENABLE_SANITIZERS requires Clang or GCC")
  endif()
endif()

install(TARGETS vmar_contact EXPORT vMARContactTargets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT vMARContactTargets NAMESPACE vmar::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vMARContact)
configure_package_config_file(cmake/vMARContactConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/vMARContactConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vMARContact)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/vMARContactConfigVersion.cmake
  VERSION ${PROJECT_VERSION} COMPATIBILITY SameMinorVersion)
install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/vMARContactConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/vMARContactConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/vMARContact)

if(CONTACT_BUILD_TESTS)
  enable_testing()
  add_executable(contact_contract tests/test_contact.c)
  target_link_libraries(contact_contract PRIVATE vmar::contact m)
  target_compile_options(contact_contract PRIVATE
    -Wall -Wextra -Werror -Wpedantic -fno-fast-math -ffp-contract=off)
  if(CONTACT_ENABLE_SANITIZERS)
    target_compile_options(contact_contract PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(contact_contract PRIVATE -fsanitize=address,undefined)
  endif()
  add_test(NAME contact_contract COMMAND contact_contract)
endif()
