#include <vector.hpp>
class _base_networkable {


public:
    uint64_t static_fields;
    uint64_t wrapper_class_ptr;
    uint64_t wrapper_class;
    uint64_t parent_class;
    uint64_t parent_static_fields;
    uint64_t object_dictionary;

    uint64_t object_dictionary_array;
    uint64_t object_dictionary_size;

    bool update() {
        if (!globals->game_assembly || !globals->base_networkable)
            return false;

        static_fields = m.read<uint64_t>(globals->base_networkable + offsets::globals::networkable_chain_1);
        wrapper_class_ptr = m.read<uint64_t>(static_fields + offsets::globals::networkable_chain_2);
        wrapper_class = decryption::decrypt_base_networkable(wrapper_class_ptr);
        parent_class = m.read<uint64_t>(wrapper_class + offsets::globals::networkable_chain_3);
        parent_static_fields = decryption::decrypt_base_networkable_list(parent_class);
        object_dictionary = m.read<uint64_t>(parent_static_fields + offsets::globals::object_directory);
        if (!object_dictionary)
            return false;

        object_dictionary_array = m.read<uint64_t>(object_dictionary + 0x10);
        object_dictionary_size = m.read<uint64_t>(object_dictionary + 0x18);

        return object_dictionary_size > 0;
    }


};

struct matrix_4x4
{
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};

class _camera {
public:
    matrix_4x4 ViewMatrix;
    Vector3 cam_pos;

    bool update() {
        // Step 1: Read the MainCamera TypeInfo (class static field container)
        uint64_t main_camera_c = m.read<uint64_t>(globals->game_assembly + 0xC024498);
        if (!main_camera_c) {
            return false;
        }

        uint64_t main_camera_static = m.read<uint64_t>(main_camera_c + 0xB8);
        if (!main_camera_static) {
            return false;
        }

        uint64_t wrapper_class = m.read<uint64_t>(main_camera_static + 0x38);
        if (!wrapper_class) {
            return false;
        }

        uint64_t camera = m.read<uint64_t>(wrapper_class + 0x10);

        // Step 5: Read ViewMatrix (used for world-to-screen projections)
        ViewMatrix = m.read<matrix_4x4>(camera + 0x30c);

        // Step 6: Read camera world position
        cam_pos = m.read<Vector3>(camera + 0x454);

        return wrapper_class != 0;
    }

    Vector2 WorldToScreen(const Vector3& World) {
        Vector3 TransposeVector{ ViewMatrix._14, ViewMatrix._24, ViewMatrix._34 };
        Vector3 RightVector{ ViewMatrix._11, ViewMatrix._21, ViewMatrix._31 };
        Vector3 UpVector{ ViewMatrix._12, ViewMatrix._22, ViewMatrix._32 };

        float W = TransposeVector.dot(World) + ViewMatrix._44;

        if (W < 0.098f) {
            return Vector2(0, 0);
        }

        float X = RightVector.dot(World) + ViewMatrix._41;
        float Y = UpVector.dot(World) + ViewMatrix._42;
        float ndcX = X / W;
        float ndcY = Y / W;

        float screenWidth = static_cast<float>(window::width);
        float screenHeight = static_cast<float>(window::height);

        return Vector2(
            (screenWidth / 2.0f) * (1.0f + ndcX),
            (screenHeight / 2.0f) * (1.0f - ndcY)
        );
    }

};

inline std::unique_ptr<_camera> camera = std::make_unique<_camera>();
inline std::unique_ptr<_base_networkable> base_networkable = std::make_unique<_base_networkable>();