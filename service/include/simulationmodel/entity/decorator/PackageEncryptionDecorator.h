#ifndef PACKAGE_ENCRYPTION_DECORATOR_H
#define PACKAGE_ENCRYPTION_DECORATOR_H

#include "PackageDecorator.h"
#include "Package.h"

/**
 * @class PackageEncryptionDecorator
 * @brief Decorator that adds encryption metadata to a Package.
 */
class PackageEncryptionDecorator : public PackageDecorator {
 private:
     std::string encryptionName = "";
     int crackChance = -1;

 public:
     /**
     * @brief Constructs an encrypted package decorator.
     * @param p Pointer to the Package to decorate.
     */
    PackageEncryptionDecorator(Package* p);
    /**
     * @brief Returns the name of the encryption type.
     */
    std::string getEncryptionName() const;
    /**
     * @brief Returns the chance (0-100) that the encryption can be cracked.
     */
    int getCrackChance() const;
    /**
     * @brief Sets the encryption type name.
     * @param name The name of the encryption.
     */
    void setEncryptionType(std::string name);
    /**
     * @brief Returns the strategy name
     */
    std::string getStrategyName() const override;
    /**
     * @brief Returns the underlying Package that is being decorated.
     */
    Package *getWrapped() const;

    bool confiscated = false;
};

#endif  // PACKAGE_ENCRYPTION_DECORATOR_H