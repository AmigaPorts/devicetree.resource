# SPDX-License-Identifier: MPL-2.0
list(TRANSFORM query_sources PREPEND "${PROJECT_SOURCE_DIR}/")
add_executable(devicetree.resource.kmod main.c tree.c ${query_sources})
target_include_directories(devicetree.resource.kmod PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} .. ${PROJECT_SOURCE_DIR}/include)
target_compile_definitions(devicetree.resource.kmod PRIVATE
    VERSION_STRING="${VERSTRING}"
    DT_VERSION=${PROJECT_VERSION_MAJOR}
    DT_REVISION=${PROJECT_VERSION_MINOR}
)
target_compile_options(devicetree.resource.kmod PRIVATE -O2 -ffreestanding -fno-common -fno-pic -msdata=none
    -fno-unwind-tables -fno-asynchronous-unwind-tables -Wall -Werror)
target_link_options(devicetree.resource.kmod PRIVATE -nostdlib -nostartfiles -Wl,--emit-relocs,-e,0
    -Wl,-T${CMAKE_CURRENT_SOURCE_DIR}/module.lds)
set_target_properties(devicetree.resource.kmod PROPERTIES LINK_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/module.lds)

install(TARGETS devicetree.resource.kmod RUNTIME DESTINATION Kickstart)
install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/os4/ DESTINATION Developer/include)
install(FILES ${PROJECT_SOURCE_DIR}/include/interfaces/devicetree.h DESTINATION Developer/include/interfaces)
install(FILES ${PROJECT_SOURCE_DIR}/sfd/devicetree_lib.sfd DESTINATION Developer/sfd)
install(FILES ${PROJECT_SOURCE_DIR}/include/resources/devicetree.h DESTINATION Developer/include/resources)
