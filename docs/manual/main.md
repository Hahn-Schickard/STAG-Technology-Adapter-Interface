# Technology Adapter Interface {#mainpage} 

This module provides access to the **Information Model Manager** module for various Technology Adapter implementations and allows them to build, register and remove Device abstractions.

@note Interface definition, inheritance and collaboration diagrams can be found in Technology_Adapter::TechnologyAdapter reference page. 

@attention Technology Adapter Implementers **SHOULD** be familiar with @ref ImplementationGuidelines and @ref AdapterLifetime guidelines and are expected to follow them.

@important Any Technology Adapter implementations **MUST** implement the Technology_Adapter::TechnologyAdapter struct for it to be detected by the system plugin manager.

A guide on how to use build Device abstractions can be found in [Device Creation](#device_creation) chapter