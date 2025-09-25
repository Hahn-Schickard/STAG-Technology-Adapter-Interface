# Technology Adapter Interface {#mainpage} 
<h2>Description</h2>

This interface provides access to **Information Model Manager** for Technology Adapter implementations. It alls implementations to create `Device` abstractions. and register them with **Information Model Repository**

@note
Any Technology Adapter implementations **MUST** implement the `Technology_Adapter::TechnologyAdapter` struct for it to be registered in **Information Model Manager**.

@attention
Technology Adapter Implementers **SHOULD** be familiar with @ref ImplementationGuidelines and @ref AdapterLifetime guidelines and are expected to follow them.

<hr>

<h3>Interface definition, inheritance and collaboration diagrams can be found in Technology_Adapter::TechnologyAdapter reference page. </h3>

<hr>

Device abstraction creation guide can be found in [Device Creation](#device_creation) chapter
