#include "PackageEncryptionDecorator.h"

PackageEncryptionDecorator::PackageEncryptionDecorator(Package *p) : PackageDecorator(p) {}

void PackageEncryptionDecorator::setEncryptionType(std::string name) {
    if (name == "helix-vortex"){
        encryptionName = "Helix-Vortex Encoding";
        crackChance = 55;
    }
    else if (name == "chrono-lattice"){
        encryptionName = "Chrono-Lattice Cipher";
        crackChance = 39;
    }
    else if (name == "obelisk-9"){
        encryptionName = "Obelisk-9 Mesh Lock";
        crackChance = 2;
    }else{
        std::cout << "Package setEncryptionType was given bad name, setting to default Helix-Vortex\n";
        encryptionName = "Helix-Vortex Encoding";
        crackChance = 55;
    }
}

std::string PackageEncryptionDecorator::getEncryptionName() const{
    return encryptionName;
}
int PackageEncryptionDecorator::getCrackChance() const{
    return crackChance;
}

std::string PackageEncryptionDecorator::getStrategyName() const {
    return sub->getStrategyName();  
}


Package* PackageEncryptionDecorator::getWrapped() const { 
    return sub; 
}