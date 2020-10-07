#ifndef __TECHNOLOGY_ADAPTER_DEVICE_BUILDER_MOCK_HPP
#define __TECHNOLOGY_ADAPTER_DEVICE_BUILDER_MOCK_HPP

#include "DeviceBuilderInterface.hpp"

#include <gmock/gmock.h>

namespace Technology_Adapter {
namespace testing {
class DeviceBuilderMock : public DeviceBuilderInterface {
public:
  MOCK_METHOD(void, buildDeviceBase,
              (const std::string &unique_id, const std::string &name,
               const std::string &desc),
              (override));
  MOCK_METHOD(std::string, addDeviceElementGroup,
              (const std::string &name, const std::string &desc), (override));
  MOCK_METHOD(std::string, addDeviceElementGroup,
              (const std::string &group_refid, const std::string &name,
               const std::string &desc),
              (override));
  MOCK_METHOD(std::string, addReadableMetric,
              (const std::string &name, const std::string &desc,
               Information_Model::DataType data_type, ReadFunctor read_cb),
              (override));
  MOCK_METHOD(std::string, addReadableMetric,
              (const std::string &group_refid, const std::string &name,
               const std::string &desc, Information_Model::DataType data_type,
               ReadFunctor read_cb),
              (override));
  MOCK_METHOD(std::string, addWritableMetric,
              (const std::string &name, const std::string &desc,
               Information_Model::DataType data_type, ReadFunctor read_cb,
               WriteFunctor write_cb),
              (override));
  MOCK_METHOD(std::string, addWritableMetric,
              (const std::string &group_refid, const std::string &name,
               const std::string &desc, Information_Model::DataType data_type,
               ReadFunctor read_cb, WriteFunctor write_cb),
              (override));
  MOCK_METHOD(std::string, addDeviceElement,
              (const std::string &group_refid, const std::string &name,
               const std::string &desc, Information_Model::ElementType type,
               Information_Model::DataType data_type,
               std::optional<ReadFunctor> read_cb,
               std::optional<WriteFunctor> write_cb),
              (override));
  MOCK_METHOD(std::shared_ptr<Information_Model::Device>, getResult, (),
              (override));
};
} // namespace testing
} // namespace Technology_Adapter

#endif //__TECHNOLOGY_ADAPTER_DEVICE_BUILDER_MOCK_HPP