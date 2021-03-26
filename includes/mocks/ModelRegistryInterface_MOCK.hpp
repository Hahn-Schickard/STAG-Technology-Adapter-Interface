#ifndef __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP

#include "../ModelRegistryInterface.hpp"

#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {
class ModelRegistryMock : public ModelRegistryInterface {
public:
  MOCK_METHOD(bool, registerDevice,
              (std::shared_ptr<Information_Model::Device> device), (override));
  MOCK_METHOD(bool, deregisterDevice, (const std::string &device_id),
              (override));
};
} // namespace testing
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_MODEL_REGISTRY_MOCK_HPP