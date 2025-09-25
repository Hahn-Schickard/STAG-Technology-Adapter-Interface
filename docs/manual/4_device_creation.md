# Device creation {#device_creation} 

Use the provided `Information_Model::DeviceBuilderPtr` from the `Technology_Adapter::TechnologyAdapter::DeviceBuilderFactory` (obtained by calling `Technology_Adapter::TechnologyAdapter::getBuilder()`) to build valid device abstractions. Once a valid instance is built save the generated device id for future de-registrations and register it via `Technology_Adapter::DeviceRegistryPtr` (obtained by calling `Technology_Adapter::TechnologyAdapter::getRegistry()`)

## Element creation

Creating most **Element** instances (all except **Group**) requires that you provide at least one callback ([lambda](https://en.cppreference.com/w/cpp/language/lambda.html), [std::bind](https://en.cppreference.com/w/cpp/utility/functional/bind.html), your own custom [callable](https://en.cppreference.com/w/cpp/named_req/Callable) object or a function pointer to a standalone C-style function) object. The following subsections will explain what callbacks to create for each **Element** type and how these callbacks would be used.  

### Creating Readables {#readable}

To create a **Readable** element, all you need is to have a way of reading the data from your modeled end device and translating it into the `Information_Model::DataVariant` value. 

Once you have both a way of reading the specific data from a specific end device and a way of translating said data into `Information_Model::DataVariant` value, you need to use them in a `Information_Model::DataVariant(void)` read callback. This callback, will be indirectly used by the **Data Consumer Adapter** implementations, when `Readable::read()` is called. Your data read does not need to be asynchronous, since `Readable::read()` method call is a blocking call. In case you encounter an error during data read or translation processes, see [Handling element callback failures](#handle_failures) section. 

@note The read value data type from the `Information_Model::DataVariant(void)` read callback **MUST** remain the same for the entire life-time of the **Readable** element.

@startuml
skinparam defaultTextAlignment center

start
:**read** callback called; <<input>>
while (read data) is (failure)
  if (can retry?) then (no)
    :throw exception; <<output>>
    end
  else (yes)
  endif
end while (success)
:transform read data to 
**Information_Model::DataVariant**;
if (transformation failure?) then (no)
  :return the transformed data; <<output>>
  stop
else (yes)
   :throw exception; <<output>>
  end
endif
@enduml

Finally, once you have the read callback, that fulfills the above diagram, you can create a **Readable** element by calling the appropriate `Information_Model::DeviceBuilder::addReadable()` methods. These methods require that you provide the element name and optional description as `Information_Model::BuildInfo` struct, the `Information_Model::DataType` of the read data value and the read callback.

### Creating Writables

When creating a **Writable** element, you first need to identify if you can also read the written values, or if you can only write them. 

If you can also read written values, you *could* add read capabilities to your element. See the [Creating Readables](#readable) section above, if you want to add read capabilities to your element, and follow the explanation on how to create a read callback.

@note The read data type **MUST** match the written data type. If you need to model elements that read one type of data, but write another, create separate **Readable** and write-only **Writable** element instances, or create a **Callable** element.

To create a **Writable** element, you need to translate a given `Information_Model::DataVariant` value into the one, your end device understands and then writing it. Such data write calls will be used by the `void(const Information_Model::DataVariant&)` write callback, which in turn is used by the **Data Consumer Adapter** implementations, when `Writable::write(const Information_Model::DataVariant&)` is called. Just like **Readable** element, your write operations do not need to be asynchronous, since `Writable::write()` method call is a blocking call. In case you encounter an error during data translation or write processes, see [Handling element callback failures](#handle_failures) section. 

@startuml
skinparam defaultTextAlignment center

start
:**write** callback is called; <<input>>
:transform given
**Information_Model::DataVariant**;
if (transformation failure?) then (no)
  while (write data) is (failure)
  if (can retry?) then (no)
    :throw exception; <<output>>
    end
  else (yes)
  endif
  end while (success)
  stop
else (yes)
  :throw exception; <<output>>
  end
endif
@enduml

Finally, once you have a write callback, that fulfills the above diagram, you can create a **Writable** element by calling the appropriate `Information_Model::DeviceBuilder::addWritable()` methods. These methods require that you provide the element name and optional description as `Information_Model::BuildInfo` struct, the `Information_Model::DataType` of the written data value, the write callback and the read callback (if your can and choose to support reading written values).

### Creating Observables

To create an **Observable** element, you will have to provide the read callback from [Creating Readables](#readable) section as well as a `void(bool)` enable notify callback, that is indirectly called by any **Data Consumer Adapter** implementations, when either the first `Observable::subscribe()` method is called, or the last `ObserverPtr` instance, that has subscribed to your modeled **Observable**, is destroyed. This callback tells you when to start/stop dispatching notifications. 

To dispatch notifications, you will use a special notifier callback `void(const Information_Model::DataVariant&)`, that you obtained from `Information_Model::DeviceBuilder::addObservable()` method call. This means that your enable notify callback object will need to have a way of getting a valid `void(const Information_Model::DataVariant&)` notifier callback instance, after it was created. Also, this enable notify callback **MUST** start dispatching notifications in a separate thread, either asynchronously reacting to any data changes you receive from the end device, or periodically reading data from your end device end then dispatching the read values as notifications. In case you encounter an error during notification process itself, see @ref Deregistration section. 

@startuml
skinparam defaultTextAlignment center

start
:**enableNotify** calllable is called; <<input>>
if (enable) then (true)
 if (is notifying?) then (no)
    :start dispatching notifications;  <<procedure>>
    stop
 else (yes)
   stop
 endif
else (false)
  if (is notifying?) then (yes)
    :stop dispatching notifications;
    stop
  else (no)
    stop
  endif
endif
@enduml

Finally, once you have the enable notify callback, that fulfills the above diagram, you can create a **Observable** element by calling the appropriate `Information_Model::DeviceBuilder::addWritable()` methods. These methods require that you provide the element name and optional description as `Information_Model::BuildInfo` struct, the `Information_Model::DataType` of the read data value, the read and the enable notify callbacks. Don't forget to save the resulting `void(const Information_Model::DataVariant&)` notifier callback from the `std::pair<std::string, std::function<void(const Information_Model::DataVariant&)>` result in your enable notify callback.

### Creating Callables

When creating a **Callable** element, you first need to identify if you need to return result to the caller or if result returning makes no sense. 

If you don't need to return a result to the caller, then all you need to do is create `void(const Information_Model::Parameters&)` execute callback and use the provided parameters argument to execute your modeled function. This callback is called indirectly by the **Data Consumer Adapter** implementations, when `Callable::execute(const Information_Model::Parameters&)` is called. The provided argument is already validated by the **Callable** implementation, so you don't need to worry if one or more of the mandatory parameters are missing, a certain parameter has the wrong data type value, or if there are more parameters than expected. If you encounter an exception during the execution of your function, you **MUST** handle it yourself instead of throwing, since `Callable::execute(const Information_Model::Parameters&)` calls are treated as fire and forget. See @ref Deregistration to decide if such exception warrants de-registration.

@startuml
skinparam defaultTextAlignment center

start
:**execute** callback is called; <<input>>
:execute task asynchronously;<<procedure>>
stop
@enduml

If you need to return a result to the caller, you will still need to implement the above mention execute callback, since callers can choose to ignore handling the result you return. 

In addition to the execute callback, you will need to create `Information_Model::ResultFuture(const Information_Model::Parameters&)` async call callback as well. 
This callback **MUST** create a valid `Information_Model::ResultFuture` instance, which holds the [`std::future<Information_Model::DataVariant>`](https://en.cppreference.com/w/cpp/thread/future.html) from your [`std::promise<Information_Model::DataVariant>`](https://en.cppreference.com/w/cpp/thread/promise.html) and a caller id value, which is used to cancel the allocation of the result. To avoid having to implement your own mechanism for creating and fulfilling `Information_Model::ResultFuture` instances, you can use the `Technology_Adapter::PromisedResponses` struct from the `ResponseRepository.hpp` header. 

Your created callback is called indirectly by the **Data Consumer Adapter** implementations, when `Callable::call(uintmaxt_t)`,`Callable::call(const Information_Model::Parameters&, uintmaxt_t)` or `Callable::asyncCall(const Information_Model::Parameters&)` are called. Same as before, the provided argument is already validated by the **Callable** implementation, however, if you encounter an exception or error during the execution of your modeled function, you **SHOULD** pass it via [`std::promise<Information_Model::DataVariant>::set_exception()`](https://en.cppreference.com/w/cpp/thread/promise/set_exception.html) or `PromisedResponses::fulfill(uintmax_t, const std::exception_ptr&)` method.

@startuml
skinparam defaultTextAlignment center

start
:**asyncCall** callback is called; <<input>>
:allocate **ResultFuture**
by calling **PromisedResponses::promise**;
:dispatch an asnychrounus task 
that will fulfill the **ResultFuture**;<<procedure>>
:return the allocated  **ResultFuture**;<<output>>
stop
@enduml

Alongside the async call callback, you will need to create `void(uintmax_t)>` cancel callback. This callback is called indirectly by the **Data Consumer Adapter** implementations, when `Callable::cancel(uintmaxt_t)` method is called, which, as previously mentioned, is used to cancel the `Information_Model::ResultFuture` instance from a `Callable::asyncCall(const Information_Model::Parameters&)` method call.

@startuml
skinparam defaultTextAlignment center

start
:**cancel** callback is called; <<input>>
:call **PromisedResponses::fulfill**
with given id and pass the **CallCanceled** exception;
stop
@enduml

Finally, once you know what kind of **Callable** element you need to model, and you have all of the required callback objects that fulfill the above diagram(s), you can create it by calling the appropriate `Information_Model::DeviceBuilder::addCallable()` methods. In case you don't need to return results to the caller, all you need is to provide the element name and optional description as `Information_Model::BuildInfo` struct, the execute callback object and supported `ParameterTypes` which will be used to validate `Callable::execute(const Information_Model::Parameters&)` argument. And in case you need to return results to the caller, you will need to additionally provide the async call and cancel callback objects.

## Handling element callback failures {#handle_failures}

If a requested element operation (for example **Readable** elements `read()` call) could not be carried out, **Technology Adapter** implementations are expected to throw a [`std::runtime_error`](https://en.cppreference.com/w/cpp/error/runtime_error) or any of it's subclasses. Additionally, implementations **MAY** completely remove the `Device` instance by de-registering it. 

There is no general rule, that states when **Technology Adapter** implementation should throw an exception, wait for an error correction or completely remove the `Device` instance. Some technologies have really detailed explanations of expected failure cases and how each case should be handled while others do not. 

In cases when there are no failure handling mechanism specifications, developers are expected to: 

* **Wait** until a standard expected operation execution time has elapsed (in most cases it is 1 second, however it may be longer) or a predefined number of retries has been executed (in most cases, 3 times, but may be larger number, if the operation requires it), and then throw a `std::runtime_error` stating that  this specific operation has timed out.
* **Throw** a `std::runtime_error` or any of it's subclasses (including custom exception types that inherit from it) with a clear and understandable exception description, when there is no way that the operation can be executed at the current time, but is expected to be operational at some future time. 
* <a name="Deregistration"> **Deregister** the `Device` instance if there is no way that the operation can be executed or recovered. Technology implementations *MUST* **throw** a `std::runtime_error` with a clear and understandable exception description stating that this operation caused the `Device` instance to deregister for every single active operation of said `Device`. This way users will not get stuck waiting for a response. If it is impractical to throw such a specific exception for all active operations, implementers *MAY* throw a more generalized exception, stating that the `Device` is being de-registered due to encountering an unrecoverable error during the execution of one of its operations. However, the offending operation must always throw an exception stating, that said operation caused the `Device` instance to deregister. This is to allow users to track down, which operation caused the malfunction. Implementations *MAY* re-register the `Device` instance without the capability to execute the failing operation. For example, if the write operation fails on a `Writable`, implementers may reregister said capability as a `Readable` instead. However, if the read operation fails on a `Readable` element, this element *MUST NOT* be modeled at all. </a>
