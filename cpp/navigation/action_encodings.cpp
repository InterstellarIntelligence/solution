#include "action_encodings.hpp"

// -----------------------------------------
// Anonymous namespace for helper functions
// DON'T EXPOSE ANYTHING OUTSIDE THIS
// -----------------------------------------
namespace {
    size_t size(const encodings::ActionDescrypter& descr) {
        size_t total_size = 1;
        for (const auto& param : descr.params) {
            total_size *= param.size;
        }
        return total_size;
    };

    size_t encode(const encodings::Action& act, const encodings::ActionDescrypter& descr) {
        size_t x = 0;

        int n = descr.params.size();
        for (auto j = n - 1; j >= 0; --j) {
            x = x * descr.params[j].size + act.params[j];
        }

        return x;
    }

    encodings::Action decode(size_t x, const encodings::ActionDescrypter& descr) {
        size_t n = descr.params.size();
        std::vector<int> params(n);

        for (size_t j = 0; j < n; ++j) {
            params[j] = x % descr.params[j].size;
            x /= descr.params[j].size;
        }

        return encodings::Action{descr.type, params};
    }

    size_t off(size_t i, const encodings::ActionSpace& space) {
        size_t offset = 0;
        for (size_t j = 0; j < i; ++j) {
            offset += size(space.actions[j]);
        }
        return offset;
    }

    size_t locate(int code, const encodings::ActionSpace& space) {
        size_t offset = 0;
        for (size_t i = 0; i < space.actions.size(); ++i) {
            size_t action_size = size(space.actions[i]);
            if (code < offset + action_size) {
                return i;
            }
            offset += action_size;
        }
        return -1; // Error: code out of bounds
    }

    size_t locate(const encodings::Action& act, const encodings::ActionSpace& space) {
        for (size_t i = 0; i < space.actions.size(); ++i) {
            if (space.actions[i].type == act.type) {
                return i;
            }
        }
        return -1; // Error: action type not found
    }

}

// -------------------------------------------
// READ THE HEADER FILE FOR SPECIFICATIONS
// -------------------------------------------

namespace encodings {
    int encode_action(const Action& act, const ActionSpace& space) {
        auto i = locate(act, space);
        if (i == - 1) {
            return -1; // Error: action type not found
        }

        size_t offset = off(i, space);
        return offset + encode(act, space.actions[i]);
    }

    Action decode_action(int code, const ActionSpace& space) {
        auto i = locate(code, space);
        if (i == -1) {
            return Action{}; // Error: code out of bounds
        }

        size_t offset = off(i, space);
        size_t x = code - offset;
        return decode(x, space.actions[i]);
    }
}

// Do not add any code below this line
// --------------------------------------------------
