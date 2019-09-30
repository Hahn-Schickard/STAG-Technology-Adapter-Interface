#include "Technology_Adapter.hpp"

using namespace std;
using namespace Information_Model;
using namespace Technology_Adapter_Component;
using namespace Information_Model_Static_Part;

bool Technology_Adapter::setBuildingAndRegistrationInterface(
    shared_ptr<BuildingAndRegistrationInterface>
        building_and_registration_interface) {
  if (!isBuildingAndRegistrationInterface()) {
    model_interface_ = move(building_and_registration_interface);
    return true;
  } else {
    return false;
  }
}

void Technology_Adapter::buildNewDevice(const string UNIQUE_ID,
                                        const string NAME, const string DESC) {
  if (isBuildingAndRegistrationInterface()) {
    model_interface_->buildDeviceBase(UNIQUE_ID, NAME, DESC);
  }
}

string Technology_Adapter::addDeviceElement(const string NAME,
                                            const string DESC,
                                            ElementType type) {
  if (isBuildingAndRegistrationInterface()) {
    return model_interface_->buildDeviceElement(NAME, DESC, type);
  } else {
    return nullptr;
  }
}

string Technology_Adapter::addDeviceElement(const string GROUP_ID,
                                            const string NAME,
                                            const string DESC,
                                            ElementType type) {
  if (isBuildingAndRegistrationInterface()) {
    return model_interface_->buildDeviceElement(GROUP_ID, NAME, DESC, type);
  } else {
    return nullptr;
  }
}

unique_ptr<Device> Technology_Adapter::getDeviceFromBuilder() {
  if (isBuildingAndRegistrationInterface()) {
    return move(model_interface_->getDevice());
  } else {
    return nullptr;
  }
}

bool Technology_Adapter::registerDeviceToModel(unique_ptr<Device> device) {
  if (isBuildingAndRegistrationInterface()) {
    return model_interface_->registerDevice(move(device));
  } else {
    return false;
  }
}

bool Technology_Adapter::deregisterDeviceFromModel(const string DEVICE_ID) {
  if (isBuildingAndRegistrationInterface()) {
    return model_interface_->deregisterDevice(DEVICE_ID);
  } else {
    return false;
  }
}

bool Technology_Adapter::isBuildingAndRegistrationInterface() {
  return model_interface_.get() != nullptr ? true : false;
}