# Adapter lifetime {#AdapterLifetime}

## STAG System activity diagram

The diagram below showcases a simplified STAG system activity overview when it comes to processing **Technology Adapter** implementations.

@startuml
|Setup|
start
:STAG system is started; <<input>>
:Configure STAG system;
|Adapter construction|
while (technology adapter available?) is (yes)
   :**create technology adapter**;
   :**set interfaces**;
   :add to built adapter list;
endwhile (no)
|Starting Adapters|
while (has next adapter in built adapters) is (yes)
    :get adapter;
    :**start adapter**;
endwhile (no)
|Running|
:normal operation; <<continuous>>
|Stopping Adapters|
:STAG shutdown is triggered; <<input>>
while (has next adapter in built adapters) is (yes)
    :get adapter;
    :**stop adapter**;
endwhile (no)
:stop STAG system;
stop
@enduml

### Adapter construction 
Each adapter implementation is first constructed when STAG system is started or after system start, once the adapter was detected.

### Interface Instantiation {#InterfaceInstantiation} 
After the adapter was created, but before it is started, STAG system will use `Technology_Adapter::TechnologyAdapter::setInterfaces()` to initialize the interfaces to internal **Information Model Manager**. This method is only called once during entire adapter lifetime. Before this method is called, interfaces are **NOT** set and **MUST** be treated as empty. 

### Starting Adapters
After the adapter interface instantiation, STAG system will call `Technology_Adapter::TechnologyAdapter::start()` method for every adapter implementation that was successfully constructed. Once called, adapter implementations should start the communication with the underlying technology and **MAY** interact with `Technology_Adapter::TechnologyAdapter::DeviceBuilderFactory` and `Technology_Adapter::DeviceRegistryPtr` instances. Adapter implementations **MUST NOT** block `Technology_Adapter::TechnologyAdapter::start()` call indefinitely and must return as soon as possible. Communication with the modeled endpoints **MUST NOT** happen before this method is called.

### Stopping Adapters
On system shutdown, STAG system will call `Technology_Adapter::TechnologyAdapter::stop()` method for every running adapter implementation. Once this happens, no new devices **SHOULD** be registered, any existing operations canceled and any communication processes stopped as soon as possible. Once all communication processes are stopped and all existing operations were canceled, the adapter implementation may return from `Technology_Adapter::TechnologyAdapter::stop()` call.

## Technology Adapter implementation sequence diagram 

The diagram below showcases a simplified example **Technology Adapter** implementation lifetime. This example does not showcase in detail how `Device` abstraction is built and registered, nor does it show how STAG system interacts with abstractions to execute various operations. The main focus of this example is to show the order of operations for standard **Technology Adapter** implementation lifetime.

@startuml
skinparam Shadowing true
autoactivate on

actor U as "User"
participant SR as "System Runner"
U->SR: start
create TAI as "Technology Adapter Implementation"
loop Every Registered Adapter Implementation
        SR->TAI: construct
        create participant TI as "Technology Implementation"
        TAI->TI: construct
        TI-->TAI:
        TAI-->SR:
        SR->>TAI: setInterfaces()
        TAI->TI: interfaceSet()
        deactivate TI
        deactivate TAI
        deactivate SR
end
loop Every Constructed Adapter Implementation
        SR->TAI: start()
        TAI->TI: start()
        create participant CT as "Thread"
        TI->CT: create
        TI-->TAI: 
        entity D as "Device"
        CT->>D: open communication
        TAI-->SR: 
end
group Communication Example
    D->TI: register device
    TI->TAI: getBuilder()
    TAI-->TI: DeviceBuilderPtr
    TI->TI: build Device abstraction
    deactivate TI
    TI->TAI: getRegistry()
    TAI-->TI: DeviceRegistryPtr
    TI->SR: DeviceRegistryPtr::registrate()
    SR->SR: handle registration
    SR-->TI: True
    deactivate SR
    deactivate TI
    deactivate TI
end
U->SR: stop
loop Every Running Adapter Implementation
        SR->TAI: stop()
        TAI->TI: stop
        CT->>D: close communication
        D-->CT: 
        deactivate D
        CT-->TI: join() 
        destroy CT
        TI-->TAI: 
        TAI-->SR:
end
@enduml
