module;

#include <glm/glm.hpp>
#include <vulkan/vulkan_raii.hpp>
#include <filesystem>
#include <chrono>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>

export module ufox_geometry_lib;

import ufox_lib;
import ufox_gpu_lib;
import ufox_engine_lib;
import ufox_nanoid;
import ufox_key;

export namespace ufox::geometry {
    /**
     *Path: "res/meshes"
     */
    constexpr std::string_view MESH_RESOURCE_PATH = "res/meshes";
    constexpr std::array<std::string_view, 2> MESH_RESOURCE_EXTENSION = {
        ".glb", ".obj"
    };

    constexpr glm::quat IDENTITY_QUAT{1.0f, 0.0f, 0.0f, 0.0f};

    inline auto MESH_MANAGER_KEY_NAME = "Mesh-Manager";
    auto MESH_MANAGER_KEY = KeyID{MESH_MANAGER_KEY_NAME};

    struct Vertex
    {
        glm::vec3 pos{0.0f};
        glm::vec3 normal{0.0f};
        glm::vec2 texCoord{0.0f};
        glm::vec3 color{0.0f};

        bool operator==(const Vertex& other) const {
            return pos == other.pos &&
                   color == other.color &&
                   texCoord == other.texCoord;
        }

        static vk::VertexInputBindingDescription getBindingDescription(){ return {0, sizeof(Vertex), vk::VertexInputRate::eVertex};}

        static std::array<vk::VertexInputAttributeDescription, 4> getAttributeDescriptions(){
            return {
                vk::VertexInputAttributeDescription(0, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, pos)),
                vk::VertexInputAttributeDescription(1, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, normal)),
                vk::VertexInputAttributeDescription(2, 0, vk::Format::eR32G32Sfloat, offsetof(Vertex, texCoord)),
                vk::VertexInputAttributeDescription(3, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, color))};
        }
    };

    struct Vertex2D{
        glm::vec3 pos;
        glm::vec2 texCoord;
        glm::vec3 color;

        static vk::VertexInputBindingDescription getBindingDescription(){ return {0, sizeof(Vertex), vk::VertexInputRate::eVertex};}

        static std::array<vk::VertexInputAttributeDescription, 4> getAttributeDescriptions(){
            return {
                vk::VertexInputAttributeDescription(0, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, pos)),
                vk::VertexInputAttributeDescription(1, 0, vk::Format::eR32G32Sfloat, offsetof(Vertex, texCoord)),
                vk::VertexInputAttributeDescription(2, 0, vk::Format::eR32G32B32Sfloat, offsetof(Vertex, color))};
        }
    };

    vk::DeviceSize VERTEX_BUFFER_SIZE         = sizeof(Vertex);

    Vertex QuadVertices[]{
        {{-0.5f, -0.5f, 0.0f}, {1.0f,1.0f,1.0f}, {1.0f, 0.0f}, {1.0f, 0.0f, 0.0f}},
        {{0.5f, -0.5f, 0.0f}, {1.0f,1.0f,1.0f}, {0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}},
        {{0.5f, 0.5f, 0.0f}, {1.0f,1.0f,1.0f}, {0.0f, 1.0f}, {0.0f, 0.0f, 1.0f}},
        {{-0.5f, 0.5f, 0.0f}, {1.0f,1.0f,1.0f}, {1.0f, 1.0f}, {1.0f, 1.0f, 1.0f}},
      };

    uint16_t QuadIndices[]{
        0, 1, 2, 2, 3, 0
      };

    constexpr auto DEFAULT_QUAD_MESH_NAME = "default_quad_mesh";


    Vertex CubeVertices[] = {
        // Back face (z = -0.5)
        {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.2f, 0.2f}, {0.0f, 0.0f}},   // 0 – reddish
        {{ 0.5f, -0.5f, -0.5f}, {0.2f, 1.0f, 0.2f}, {1.0f, 0.0f}},   // 1 – greenish
        {{ 0.5f,  0.5f, -0.5f}, {0.2f, 0.2f, 1.0f}, {1.0f, 1.0f}},   // 2 – blueish
        {{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f, 0.2f}, {0.0f, 1.0f}},   // 3 – yellowish

        // Front face (z = +0.5)
        {{-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},   // 4 – magenta
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 1.0f}, {1.0f, 0.0f}},   // 5 – cyan
        {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}},   // 6 – white
        {{-0.5f,  0.5f,  0.5f}, {0.7f, 0.7f, 0.7f}, {0.0f, 1.0f}},   // 7 – light gray
    };

    uint16_t CubeIndices[] = {
        0, 1, 2,    2, 3, 0,      // back
        4, 5, 6,    6, 7, 4,      // front
        0, 1, 5,    5, 4, 0,      // bottom
        3, 2, 6,    6, 7, 3,      // top
        0, 3, 7,    7, 4, 0,      // left
        1, 2, 6,    6, 5, 1       // right
    };

    inline const auto DEFAULT_CUBE_MESH_NAME = "default_cube_mesh";

    inline const auto QUAD = "quad";
    inline const auto CUBE = "cube";

    inline const KeyID BUILTIN_QUAD_ID  {QUAD};
    inline const KeyID BUILTIN_CUBE_ID  {CUBE};

    struct Mesh final : engine::ResourceBase {
        std::vector<Vertex>                     vertices{};
        std::vector<uint16_t>                   indices{};

        std::optional<gpu::Buffer>      vertexBuffer{};
        std::optional<gpu::Buffer>      indexBuffer{};

        explicit Mesh(const std::string_view name_view, const std::span<Vertex>& _vertices, const std::span<uint16_t>& _indices, const KeyID& cid_): ResourceBase(name_view, cid_) {
            vertices.assign(std::begin(_vertices), std::end(_vertices));
            indices.assign(std::begin(_indices), std::end(_indices));
        }

        [[nodiscard]] bool hasValidGeometry() const noexcept { return !vertices.empty(); }
        [[nodiscard]] bool hasGpuResources() const noexcept override { return vertexBuffer.has_value() && indexBuffer.has_value(); }
        [[nodiscard]] uint32_t vertexCount() const noexcept { return static_cast<uint32_t>(vertices.size()); }
        [[nodiscard]] uint32_t indexCount() const noexcept { return static_cast<uint32_t>(indices.size()); }

        void releaseGpuResources() noexcept override{
            vertexBuffer.reset();
            indexBuffer.reset();
        }

    };
}

export namespace ufox::geometry::discadelta {
    enum class FlexDirection : uint8_t {
        eColumn,
        eRow
    };

    enum class PositionMode {
        eRelative,
        eAbsolute
    };

    enum class LengthMode {
        eFlat,
        eAuto,
        ePercentage
    };


    struct Length {
        LengthMode mode{LengthMode::eAuto};
        float value{0.0f};

        constexpr Length() = default;

        constexpr Length(LengthMode _mode, float _value) : mode(_mode),  value(_value){}

        constexpr Length(float v) noexcept
            : value{v} {}

        constexpr operator float() const noexcept {
            return value;
        }
    };

    enum class JustifyContentMode : uint8_t {
        eStart,          // Default - pack from start
        eCenter,         // Center the whole group
        eEnd,            // Pack from end
        eSpaceBetween,   // Distribute with equal gaps (no gap at edges)
        eSpaceAround,    // Equal space around each item
        eSpaceEvenly     // Equal space including before first and after last
    };

    enum class AlignMode {
        eAuto,
        eStart,
        eCenter,
        eEnd,
        eStretch
    };

    struct AxisSlice {
        float main{};
        float cross{};

        // Build from a (width, height) pair given a direction flag.
        [[nodiscard]] static constexpr AxisSlice from(
            float w, float h, bool isRow) noexcept
        {
            return isRow ? AxisSlice{w, h} : AxisSlice{h, w};
        }

        // Reconstruct a (width, height) pair from axis values.
        [[nodiscard]] constexpr std::pair<float,float> toWH(bool isRow) const noexcept {
            return isRow ? std::pair{main, cross} : std::pair{cross, main};
        }
    };

    struct SizeMetrics {
        float targetWidth{};
        float targetHeight{};
        bool  isRow{};
        bool  isCompression{};
    };

    struct CompressCascade {
        float remainDistance{};   // available space after solidified minimum
        float remainCapacity{};   // total compressible capacity
        float ownBase{};          // this child's validated base size
    };

    struct ExpandCascade {
        bool  active{};
        float totalDelta{};       // total expansion budget
        float totalRatio{};       // sum of expand ratios
    };

    struct ExpandSizeInfo {
        float base{};             // current validated base
        float maxDelta{};         // how much this child can grow
    };

    struct DiscadeltaRectLayoutStyleBase {
        PositionMode                    positionMode {PositionMode::eRelative};
        Length                          width{};
        Length                          height{};
        Length                          minWidth{};
        Length                          minHeight{};
        Length                          maxWidth{};
        Length                          maxHeight{};

        float                          borderTopWidth = 0.0f;
        float                          borderBottomWidth = 0.0f;
        float                          borderRightWidth = 0.0f;
        float                          borderLeftWidth = 0.0f;
        float                          borderTopLeftRadius = 0.0f;
        float                          borderTopRightRadius = 0.0f;
        float                          borderBottomLeftRadius = 0.0f;
        float                          borderBottomRightRadius = 0.0f;
        float                          marginTop = 0.0f;
        float                          marginBottom = 0.0f;
        float                          marginLeft = 0.0f;
        float                          marginRight = 0.0f;

        size_t                          order {0};
        FlexDirection                   direction {FlexDirection::eColumn};
        float                           flexCompress {1.0f};
        float                           flexExpand {1.0f};

        JustifyContentMode              justifyContent {JustifyContentMode::eStart};
        AlignMode                       alignSelf {AlignMode::eAuto};
        AlignMode                       alignItems {AlignMode::eStretch};
        //AlignMode                       alignContent {AlignMode::eStretch};

        [[nodiscard]] glm::vec4 getBorderThicknessSet() const noexcept {
            return {borderTopWidth, borderRightWidth, borderBottomWidth, borderLeftWidth};
        }


        [[nodiscard]] glm::vec4 getMarginSet() const noexcept {
            return {marginTop, marginRight, marginBottom, marginLeft};
        }

        [[nodiscard]] constexpr glm::vec2 getMarginSpace() const noexcept {
            const float x = marginLeft + marginRight;
            const float y = marginTop + marginBottom;
            return {x, y};
        }

        [[nodiscard]] constexpr glm::vec2 getBorderThicknessSpace() const noexcept {
            const float x = borderLeftWidth + borderRightWidth;
            const float y = borderTopWidth + borderBottomWidth;
            return {x, y};
        }

        [[nodiscard]] glm::vec2 getCropOutSpace() const noexcept {
            const float x = marginLeft + marginRight + borderLeftWidth + borderRightWidth;
            const float y = marginTop + marginBottom + borderTopWidth + borderBottomWidth;
            return {x, y};
        }

        [[nodiscard]]  glm::vec2 getImageBRSpaceOffset() const noexcept {
            const float x = marginRight + borderRightWidth;
            const float y = marginBottom + borderBottomWidth;
            return {x, y};
        }

        [[nodiscard]] glm::vec2 getUVTopLeftOffset() const noexcept {
            const float x = marginLeft + borderLeftWidth;
            const float y = marginTop + borderTopWidth;
            return {x, y};
        }
    };
}

export namespace ufox::geometry::gltf {

    constexpr uint32_t GLB_MAGIC           = 0x46546C67u;   // "glTF"
    constexpr uint32_t GLB_VERSION         = 2u;
    constexpr uint32_t CHUNK_TYPE_JSON     = 0x4E4F534Au;   // "JSON"
    constexpr uint32_t CHUNK_TYPE_BIN      = 0x004E4942u;   // "BIN\0"

    struct GlbHeader {
        uint32_t magic   {0};
        uint32_t version {0};
        uint32_t length  {0};       // total file size
    };

    struct GlbChunkHeader {
        uint32_t chunkLength {0};
        uint32_t chunkType   {0};
    };

    enum class ComponentType : uint16_t {
        eByte           = 5120,
        eUnsignedByte   = 5121,
        eShort          = 5122,
        eUnsignedShort  = 5123,
        eUnsignedInt    = 5125,
        eFloat          = 5126,
    };

    enum class AccessorType : uint8_t {
        eScalar = 1,
        eVec2   = 2,
        eVec3   = 3,
        eVec4   = 4,
        // matrices skipped for now
    };


}

namespace std {
    template <>
    struct hash<ufox::geometry::Vertex>{
        size_t operator()(ufox::geometry::Vertex const &vertex) const noexcept{
            return (hash<glm::vec3>()(vertex.pos) ^ hash<glm::vec3>()(vertex.color) << 1) >> 1 ^ hash<glm::vec2>()(vertex.texCoord) << 1;
        }
    };
}



