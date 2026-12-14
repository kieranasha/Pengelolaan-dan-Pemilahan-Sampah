#include "model.hpp"

namespace k03 {

const char* statusToString(RecordStatus status) {
    switch (status) {
        case RecordStatus::VALID:
            return "VALID";
        case RecordStatus::DATA_INCOMPLETE:
            return "DATA_INCOMPLETE";
        case RecordStatus::INVALID:
            return "INVALID";
    }
    return "INVALID";
}

bool isJenisValid(const std::string& value) {
    return value == "ORGANIK" || value == "ANORGANIK_DAUR_ULANG" ||
           value == "RESIDU" || value == "B3";
}

bool isKarakteristikValid(const std::string& value) {
    return value == "MUDAH_TERURAI" ||
           value == "DAPAT_DIDAUR_ULANG" || value == "RESIDU" ||
           value == "BERBAHAYA";
}

}  // namespace k03
