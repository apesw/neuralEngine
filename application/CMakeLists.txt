# Applications

if(NEURAL_BUILD_DESKTOP)
        add_subdirectory(ned)
endif()

if(NEURAL_BUILD_CLI)
        add_subdirectory(ted)
endif()

if(NEURAL_BUILD_TRAINERS)
        add_subdirectory(trainers)
endif()

