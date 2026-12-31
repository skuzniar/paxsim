target_sources(PAXSim 
    PUBLIC
    BTIServer.h
    PRIVATE
    BTIServer.cpp
)

target_sources(PAXSimClient 
    PUBLIC
    BTIClient.h
    PRIVATE
    BTIClient.cpp
)

target_include_directories(PAXSim PRIVATE 
)

target_link_libraries(PAXSim PRIVATE 
)

target_include_directories(PAXSimClient PRIVATE 
)

target_link_libraries(PAXSimClient PRIVATE 
)

