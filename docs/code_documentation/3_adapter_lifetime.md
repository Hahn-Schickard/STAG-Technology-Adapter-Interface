# Adapter lifetime {#AdapterLifetime}

The diagram below showcases a simplified example Technology Adapter Implementation lifetime. This example does not showcase how `Device` abstraction is built and registered, nor does it show how STAG system interacts with abstractions to execute various operations. The main focus of this example is to show the order of operations for standard Technology Adapter implementation lifetime.

@startuml
skinparam Shadowing true

actor U as "User"
participant SR as "System Runner"
U->SR: start
create TAI as "Technology Adapter Implementation"
loop Every Registered Adapter Implementation
        activate SR  
        SR->TAI: construct
        activate TAI
        create participant TI as "Technology Implementation"
        TAI->TI: construct
        TI-->TAI:     
        TAI-->SR: 
        deactivate TAI    
        SR->>TAI: setInterfaces()
        deactivate SR 
end
loop Every Constructed Adapter Implementation
        SR->TAI: start()
        activate TAI
        activate SR
        activate TI
        TAI->TI: start()
        create participant CT as "Thread"
        TI->CT: create
        TI-->TAI: 
        deactivate TI 
        activate CT
        entity D as "Device"
        CT->>D: open communication
        TAI-->SR: 
        deactivate TAI   
        deactivate SR 
end
group Communication Example
    D->TI: register device
    activate TI
    TI->TAI: getDeviceBuilder()
    TAI-->TI: NonemptyDeviceBuilderPtr
    TI->TAI: registrate()
    activate TAI
    TAI-->TI: True
    deactivate TAI
    deactivate TI
end
U->SR: stop
activate SR
loop Every Running Adapter Implementation
        SR->TAI: stop()
        activate TAI
        TAI->TI: stop
        activate TI
        CT->>D: close communication
        CT-->TI: join()
        deactivate CT
        TI-->TAI: 
        deactivate TI
        TAI-->SR: 
        deactivate TAI
end
deactivate SR
@enduml


### Adapter construction
Each adapter implementation is first constructed when STAG system is started or after system start, once the adapter was detected.

### Interface Instantiation {#InterfaceInstantiation}
After the adapter was created, but before it is started, STAG system will use `Technology_Adapter::TechnologyAdapterInterface::setInterfaces()` to initialize the interfaces to internal **Information Model Manager**. This method is only called once during entire adapter lifetime. Before this method is called, interfaces are **NOT** set and **MUST** be treated as empty. 

### Adapter start
After that, STAG system will call `Technology_Adapter::TechnologyAdapterInterface::start()` method for every adapter implementation that was successfully constructed. Once called, adapter implementations should start the communication with the underlying technology and **MAY** interact with `Information_Model::DeviceBuilderInterfacePtr` and `Technology_Adapter::NonemptyDeviceRegistryPtr` instances. Adapter implementations **MUST NOT** block `Technology_Adapter::TechnologyAdapterInterface::start()` call indefinitely and must return as soon as possible. Communication with the modeled endpoints **MUST NOT** happen before this method is called.

### Adapter stop
On system shutdown, STAG system will call `Technology_Adapter::TechnologyAdapterInterface::stop()` method for every running adapter implementation. Once this happens, no new devices **SHOULD** be registered, any existing operations canceled and any communication processes stopped as soon as possible. Once all communication processes are stopped and all existing operations were canceled, the adapter implementation may return from `Technology_Adapter::TechnologyAdapterInterface::stop()` call.