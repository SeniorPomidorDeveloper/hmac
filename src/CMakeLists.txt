include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(hmac_sha256
    hmac_sha256.cpp
)

target_include_directories(hmac_sha256
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(hmac_sha256 PUBLIC OpenSSL::Crypto)

install(TARGETS hmac_sha256
    EXPORT HMAC
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT HMAC
    FILE HMAC.cmake
    NAMESPACE HMAC::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/HMAC
)

configure_package_config_file(
    ${PROJECT_SOURCE_DIR}/cmake/HMAC.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/HMACConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/HMAC
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/HMACConfig.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/HMAC
)
