#include "TechnologyAdapter.hpp"

using namespace std;
using namespace Information_Model;
using namespace Information_Access_Manager;
using namespace Information_Model_Static_Part;

bool TechnologyAdapter::setBuildingAndRegistrationInterface(
    shared_ptr<BuildingAndRegistrationInterface>
        building_and_registration_interface) {
  if (!model_interface_) {
    model_interface_ = building_and_registration_interface;
    return true;
  } else {
    return false;
  }
}

bool TechnologyAdapter::buildNewDevice(const string &UNIQUE_ID,
                                       const string &NAME, const string &DESC) {
  if (model_interface_) {
    model_interface_->buildDeviceBase(UNIQUE_ID, NAME, DESC);
    return true;
  } else {
    return false;
  }
}

string TechnologyAdapter::addDeviceElement(const string &NAME,
                                           const string &DESC,
                                           ElementType type) {
  if (model_interface_) {
    return model_interface_->buildDeviceElement(NAME, DESC, type);
  } else {
    return string();
  }
}

string TechnologyAdapter::addDeviceElement(const string &GROUP_ID,
                                           const string &NAME,
                                           const string &DESC,
                                           ElementType type) {
  if (model_interface_) {
    return model_interface_->buildDeviceElement(GROUP_ID, NAME, DESC, type);
  } else {
    return string();
  }
}

shared_ptr<Device> TechnologyAdapter::getDeviceFromBuilder() {
  if (model_interface_) {
    return move(model_interface_->getDevice());
  } else {
    return nullptr;
  }
}

bool TechnologyAdapter::registerDeviceToModel(shared_ptr<Device> device) {
  if (model_interface_) {
    return model_interface_->registerDevice(move(device));
  } else {
    return false;
  }
}

bool TechnologyAdapter::deregisterDeviceFromModel(const string &DEVICE_ID) {
  if (model_interface_) {
    return model_interface_->deregisterDevice(DEVICE_ID);
  } else {
    return false;
  }
}
