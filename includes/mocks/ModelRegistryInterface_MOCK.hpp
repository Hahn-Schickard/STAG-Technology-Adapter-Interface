#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP

#include "../ModelRegistryInterface.hpp"

#include <functional>
#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {

using RegistrationHandler =
    std::function<bool(Information_Model::NonemptyDevicePtr)>;
using RegistrationHandlerPtr = std::shared_ptr<RegistrationHandler>;
using DeregistrationHandler = std::function<bool(const std::string&)>;
using DeregistrationHandlerPtr = std::shared_ptr<DeregistrationHandler>;

struct ModelRegistryMock : public ModelRegistryInterface {
  ModelRegistryMock()
      : ModelRegistryMock(
            RegistrationHandlerPtr(), DeregistrationHandlerPtr()) {}
  ModelRegistryMock(RegistrationHandlerPtr registrator)
      : ModelRegistryMock(registrator, DeregistrationHandlerPtr()) {}
  ModelRegistryMock(DeregistrationHandlerPtr deregistrator)
      : ModelRegistryMock(RegistrationHandlerPtr(), deregistrator) {}
  ModelRegistryMock(RegistrationHandlerPtr registrator,
      DeregistrationHandlerPtr deregistrator)
      : registrator_(registrator), deregistrator_(deregistrator) {
    if (registrator_) {
      ON_CALL(*this, registerDevice)
          .WillByDefault(
              [this](Information_Model::NonemptyDevicePtr device) -> bool {
                return registrator_->operator()(device);
              });
    }
    if (deregistrator_) {
      ON_CALL(*this, deregisterDevice)
          .WillByDefault([this](const std::string& device_id) -> bool {
            return deregistrator_->operator()(device_id);
          });
    }
  }

  MOCK_METHOD(bool, registerDevice,
      (Information_Model::NonemptyDevicePtr /* device */), (override));
  MOCK_METHOD(
      bool, deregisterDevice, (const std::string& /* device_id */), (override));

private:
  RegistrationHandlerPtr registrator_;
  DeregistrationHandlerPtr deregistrator_;
};
} // namespace testing
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP