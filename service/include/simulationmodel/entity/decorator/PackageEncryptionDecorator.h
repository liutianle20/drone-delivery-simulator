#ifndef PACKAGE_ENCRYPTION_DECORATOR_H
#define PACKAGE_ENCRYPTION_DECORATOR_H

#include "PackageDecorator.h"
#include "Package.h"

class PackageEncryptionDecorator : public PackageDecorator {
 private:
     std::string encryptionName = "";
     int crackChance = -1;

 public:
    PackageEncryptionDecorator(Package* p);
    std::string getEncryptionName() const;
    int getCrackChance() const;

    void setEncryptionType(std::string name);

    std::string getStrategyName() const override;
    Package *getWrapped() const;

    bool confiscated = false;
};

#endif  // PACKAGE_ENCRYPTION_DECORATOR_H