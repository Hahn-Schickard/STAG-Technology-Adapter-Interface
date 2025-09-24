# Device creation {#device_creation} 

Use the provided `Information_Model::DeviceBuilderPtr` from the `Technology_Adapter::TechnologyAdapter::DeviceBuilderFactory` (obtained by calling `Technology_Adapter::TechnologyAdapter::getBuilder()`) to build valid device abstractions. Once a valid instance is built save the generated device id for future de-registrations and register it via `Technology_Adapter::DeviceRegistryPtr` (obtained by calling `Technology_Adapter::TechnologyAdapter::getRegistry()`)

## Creating Readables {#readable}

To create a **Readable** element, all you need is to have a way of reading the data and translating it into the `Information_Model::DataVariant` value. 

## Creating Writables

When creating a **Writable** element, you first need to identify if you can also read the written values, or if you can only write them. 

If you can also read written values, you could add read capabilities to your element. See [Creating Readables](#readable) section above.

To create a **Writable** element, you need to translate `Information_Model::DataVariant` incoming value into the one, your element understands and writing it to your end device.

## Creating Observables

## Creating Callables

## Handling element callback failures

If a requested element operation (for example **Readable** elements `read()` call) could not be carried out, **Technology Adapter** implementations are expected to throw a [`std::runtime_error`](https://en.cppreference.com/w/cpp/error/runtime_error) or any of it's subclasses. Additionally, implementations **MAY** completely remove the `Device` instance by de-registering it. 

There is no general rule, that states when **Technology Adapter** implementation should throw an exception, wait for an error correction or completely remove the `Device` instance. Some technologies have really detailed explanations of expected failure cases and how each case should be handled while others do not. 

In cases when there are no failure handling mechanism specifications, developers are expected to: 

* **Wait** until a standard expected operation execution time has elapsed (in most cases it is 1 second, however it may be longer) or a predefined number of retries has been executed (in most cases, 3 times, but may be larger number, if the operation requires it), and then throw a `std::runtime_error` stating that  this specific operation has timed out.
* **Throw** a `std::runtime_error` or any of it's subclasses (including custom exception types that inherit from it) with a clear and understandable exception description, when there is no way that the operation can be executed at the current time, but is expected to be operational at some future time. 
* <a name="Deregistration"> **Deregister** the `Device` instance if there is no way that the operation can be executed or recovered. Technology implementations *MUST* **throw** a `std::runtime_error` with a clear and understandable exception description stating that this operation caused the `Device` instance to deregister for every single active operation of said `Device`. This way users will not get stuck waiting for a response. If it is impractical to throw such a specific exception for all active operations, implementers *MAY* throw a more generalized exception, stating that the `Device` is being deregistrated due to encountering an unrecoverable error during the execution of one of its operations. However, the offending operation must always throw an exception stating, that said operation caused the `Device` instance to deregister. This is to allow users to track down, which operation caused the malfunction. Implementations *MAY* re-register the `Device` instance without the capability to execute the failing operation. For example, if the write operation fails on a `Writable`, implementers may reregister said capability as a `Readable` instead. However, if the read operation fails on a `Readable` element, this element *MUST NOT* be modeled at all. </a>
