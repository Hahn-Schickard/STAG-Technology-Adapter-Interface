# Changelog
## [0.5.0] - 2025.09.29
### Added 
 - `PromisedResponses` struct
 - `makeDummyModelRepo()` helper function
 - `DeviceBuilderFactoryNotSet` exception
 - `ModelRepositoryNotSet` exception
 - `libcuckoo` v0.3.1 as an invisible dependency
 - `information_model_mocks` v0.1 as a test dependency
 -  device abstraction creation documentation

### Changed
 - `TechnologyAdapterInterface` into `TechnologyAdapter` struct with compiled sources
 - `ModelRepositoryInterface` into pure abstract `ModelRepository` struct
 - `DeviceRegistry` to have compiled sources
 - `information_model` dependency to v0.5 and made it transient
 - adapter lifetime documentation to include stag system activity diagram

### Removed 
 - `nonempty` dependencys
 - `Nonempty*` aliases
 - `TechnologyAdapterMock`
 - `ModelRepositoryMock`
 - direct `gtest` dependency

## [0.4.0] - 2025.03.06
### Added
  - **explicit** specifier to `DeviceRegistry(const NonemptyModelRepositoryInterfacePtr&)`, `TechnologyAdapterInterface(const std::string&)` ctors
  - nested try-catch block for `~TechnologyAdapterInterface` dtor
  - `TechnologyAdapterInterface::name()` method

### Changed
 - `HaSLL` dependency to v0.4
 - `Information_Model` dependency to v0.4
 - `gtest` dependency to v1.16
 - `TechnologyAdapterInterface` classes `getDeviceBuilder()`, `getDeviceRegistry()` methods to be **const**
 - `TechnologyAdapterInterface::name` field to be **private**
 - `TechnologyAdapterInterface::logger` field to be **protected**
 - Nested `Technology_Adapter::testing` namespaces into a concatenated one
 
### Removed 
 - copy ctor and assignment operator for `TechnologyAdapterInterface`

## [0.3.0] - 2024.02.07
### Added
 - `TechnologyAdapterInterface::DeviceBuilderFactory` to create new `Information_Model::DeviceBuilderPtr` instances
 - implementation guidelines
 - adapter lifetime clarification

### Changed
 - `TechnologyAdapterInterface::getDeviceBuilder()` to obtain the builder from `TechnologyAdapterInterface::DeviceBuilderFactory`
 - `ModelRepositoryInterface::add()` parameter to `const Information_Model::NonemptyDevicePtr&`
 - `DeviceRegistry::registrate()` parameter to `const Information_Model::NonemptyDevicePtr&`
 - `ModelRepositoryMock::add()` mock method parameter to `const Information_Model::NonemptyDevicePtr&`
 - `TechnologyAdapterInterface::setInterfaces()` parameters to use **const&** 
 - `DeviceRegistry` to have it's own header file
 - `TechnologyAdapterInterface::start()` to throw `std::logic_error` instead of `std::runtime_error` if 
 `TechnologyAdapterInterface::setInterfaces()` was not called

### Removed
 - `TechnologyManagerInterface` class
 - `TechnologyManagerInterfaceMock` class

## [0.2.2] - 2023.07.28
### Added
 - STAG logo to documentation 

### Removed 
 - code coverage hooks from conan package 

## [0.2.1] - 2023.07.19
### Changed
 - conan recipe to use conan v2 syntax
 - CMake requirement to 3.24
 - conan cmake integration to use conan v2 engine

## [0.2.0] - 2023.06.28 
### Added 
 - `DeviceRegistry` class to wrap `ModelRepositoryInterface`
 - `NonemptyModelRepositoryInterfacePtr`

### Changed
 - Information_Model dependency to fuzzy v0.3
 - **ModelRegistryInterface.hpp** into **ModelRepositoryInterface.hpp**
 - **ModelRegistryInterface_MOCK.hpp** to **ModelRepositoryInterface_MOCK.hpp**
 - `testing::RegistrationHandler` type
 - `ModelRegistryInterface` into `ModelRepositoryInterface` 
 - `ModelRegistryInterface::registerDevice()` into `ModelRepositoryInterface::add()`  
 - `ModelRegistryInterface::deregisterDevice()` into `ModelRepositoryInterface::remove()`
 - **TechnologyAdapter.hpp** into **TechnologyAdapterInterface.hpp**
 - `TechnologyAdapter` into `TechnologyAdapterInterface`
 - `TechnologyAdapter::setInterfaces()` to only accept **NonemptyPtr** types
 - `TechnologyAdapter::get*()` to only return **NonemptyPtr** types
 - `TechnologyAdapter::ModelRegistryPtr()` to `TechnologyAdapterInterface::DeviceRegistryPtr()`
 - `TechnologyAdapter::getModelRegistry()` to `TechnologyAdapterInterface::getDeviceRegistry()`
 - `TechnologyAdapter::getDeviceBuilder()` return type to `Information_Model::NonemptyDeviceBuilderInterfacePtr`

### Removed
  - `TechnologyAdapter::getAdapterName()` 
  - `TechnologyAdapter::getLogger()`

## [0.1.10] - 2022.11.17
### Changed
 - conan packaging recipe
 - gtest dependency to fuzzy v1.11
 - Information_Model dependency to fuzzy v0.2
 - HaSLL dependency to fuzzy v0.3

## [0.1.9] - 2022.10.04
### Changed
 - HaSLL dependency version to 0.3.1
 - Information_Model dependency version to 0.2.1

## [0.1.8] - 2022.02.02
### Changed
 - Information_Model dependency version to 0.2.0

## [0.1.7] - 2021.11.05
### Changed
 - Information_Model to 0.1.6
 - unused method parameters to comment blocks
 - `ModelRegistryInterface` pure virtual methods into virtual methods with base implementation that throws a `runtime_error` exception
 - `TechnologyManagerInterface` pure virtual methods into virtual methods with base implementation that throws a `runtime_error` exception
 - `TechnologyAdapter` pure virtual methods into virtual method with base implementation that throws a `runtime_error` exception

## [0.1.6] - 2021.05.11
### Fixed
 - spelling mistakes

### Changed
 - `TechnologyAdapterMock` to use GTest 1.10.0 notation

### Added
 - `ModelRegistryMock` support for `registerDevice()` callback
 - `ModelRegistryMock` support for `deregisterDevice()` callback

## [0.1.5] - 2021.04.01
### Changed
 - include paths to resolve potential header inclusion conflicts
 - Information_Model to 0.1.5

### Added
 - Example runner
 - Valgrind memory leak check

## [0.1.4] - 2020.11.16
### Added
 - `DeviceBuilderInterface`
 - `DeviceBuilderMock`
 - `ModelRegistryInterface`
 - `ModelRegistryMock`
 - Information Model 0.1.4 dependency
 - Documentation to new classes

### Changed
 - `TechnologyAdapter` to use integrated interfaces instead of the external Device_Building_And_Registration
 - technology_adapter_tests.cc to use `DeviceBuilderMock` and `ModelRegistryMock` instances

### Removed
 - Device_Building_And_Registration dependency
 - `Information_Access_Manager` namespace

## [0.1.3] - 2020.10.02
### Added
 - Test cases for start and stop methods
 - start and stop method documentation

### Changed
 - Device_Building_And_Registration to 0.1.2
 - `TechnologyAdapter_MOCK`
 - `start()` to throw runtime error when Device_Building_And_Registration interface is not set

### Removed
 - Stoppable dependency
 - Test cases for stoppable implementation

## [0.1.2] - 2020.09.30
### Changed
 - Stoppable to a conan package
 - Conan recipe to work as a header only package

### Added
 - Failing test case to `TechnologyAdapterMock` for `setBuildingAndRegistrationInterface` method

## [0.1.1] - 2020.09.28
### Changed
 - Device Building And Registration to v0.1.1
 - reactivated unit tests

## [0.1.0] - 2020.09.17
### Removed
 - unit tests

### Changed
 - CMakeLists.txt to use Cmake 3.x best practices
 - auto generated doc style
 - utility scripts to use python

### Added
 - Separate _MOCK directory
 - conan package configuration
 - License
 - Contributing
 - conan dependency handling
 - conan packaging
 - conan package integration test

## [Initial Commit] - 2020.02.06
### Added
 - Moved the `Device` builder part from the Information Model Manager
 - Changelog
 - Authors
 - License placeholder
 - Readme
 - conan package support
 - Device Test Suite
 - Indexed search within `DeviceImplementation`

### Changed
 - `DeviceElementGroup` `getSubelement` method
 - `DeviceBuilder`
 - Cmake target name to Device_Builder

### Removed
 - Old test cases
 - `DeviceElementGroup::findSubelement` method
