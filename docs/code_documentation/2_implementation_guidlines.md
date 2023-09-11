# Implementation guidelines {#ImplementationGuidelines}

When implementing `Technology_Adapter::TechnologyAdapterInterface`, there are a few key things to keep in mind to ensure that your Adapter implementation works as expected. 

1. Your `Technology_Adapter::TechnologyAdapterInterface` implementation must be inside Technology_Adapter namespace only. Namespace redefinition or namespace nesting is not allowed. This ensures that STAG System can find your `TechnologyAdapter` implementation symbols and load them properly. 
2. `Technology_Adapter::TechnologyAdapterInterface` implementation **SHOULD** only import what it needs to start/stop the communication process and use `Information_Model::DeviceBuilderInterfacePtr` and `Technology_Adapter::DeviceRegistryPtr` instances. Any extra implementation detail **SHOULD** be unreachable to STAG System. This is to ensure that STAG System can only create/destroy and start/stop your `TechnologyAdapter` implementation.
3. Interactions with `Information_Model::DeviceBuilderInterfacePtr` and `Technology_Adapter::DeviceRegistryPtr` instances **SHOULD** only start after `Technology_Adapter::TechnologyAdapterInterface::start()`. This helps STAG System to ensure that interactions with the internal **Information Model** are executed when expected.
4. Construction of your `TechnologyAdapter` implementation **MUST** be as swift as possible and **MUST NOT** block for an extended period of time. This is to ensure that STAG System can instantiate various `TechnologyAdapter` implementations swiftly and efficiently.
5. Communication processes **MUST** start only after `Technology_Adapter::TechnologyAdapterInterface::start()` was called. This is to ensure that construction of your `TechnologyAdapter` implementation is as swift as possible, as well as ensuring that no unexpected behavior occurs.    
6. `Technology_Adapter::TechnologyAdapterInterface::start()` implementation **MUST** always be implemented in a non-blocking fashion.
7. <a id=OverridingStart> When overriding `Technology_Adapter::TechnologyAdapterInterface::start()` method, implementations **MUST** always call the base method at the beginning of the overriding method as follows: </a>
```cpp
ExampleAdapterImplementation::start(){
    TechnologyAdapterInterface::start(); 
    // rest of your implementation
}
```
This ensures that your `TechnologyAdapter` implementation is only started after the all of the required interfaces were instantiated. 
8. <a id=OverridingStop> When overriding `Technology_Adapter::TechnologyAdapterInterface::stop()` method, implementations **SHOULD** call the base method at the end of the overriding method as follows:</a>
```cpp
ExampleAdapterImplementation::stop(){
    // your implementation
    TechnologyAdapterInterface::stop(); 
}
```
This marks when your `TechnologyAdapter` implementation was stopped in the log file.