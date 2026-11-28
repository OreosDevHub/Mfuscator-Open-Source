#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>

#if defined(_WIN32)
#define MF_EXPORT extern "C" __declspec(dllexport)
#else
#define MF_EXPORT extern "C"
#endif

namespace mfuscator {

constexpr std::uint64_t kBlobKey = 0x656173452549d30dULL;
constexpr std::size_t kBlobSize = 0x153a;

constexpr std::uint8_t kSourceNameKey[8] = {0x73, 0x45, 0x7d, 0xc7, 0xb1, 0xb3, 0xb5, 0xe9};
constexpr std::uint8_t kHeaderNameKey[8] = {0x75, 0x55, 0x4d, 0xd5, 0x37, 0xd7, 0x6b, 0xd7};

constexpr const char* kEncLibSource = "MSuEncLib.cpp";
constexpr const char* kEncLibHeader = "MSuEncLib.h";

using DebugCallback = void*;

DebugCallback g_debugCallback = nullptr;
std::string g_blobText;

inline constexpr char kVersionText[5] = {'1', '.', '1', '.', '6'};

std::uint8_t* BlobStorage();

void PrepareImpl(const std::string& first, const std::string& second, bool flag);
void ModifyImpl(const std::string& first, const std::string& second, const std::string& third);
bool RestoreImpl(const std::string& first);

void XorPeriodic(std::uint8_t* data, std::size_t length, const std::uint8_t (&key)[8]) {
    for (std::size_t i = 0; i < length; ++i) {
        data[i] ^= key[i & 7];
    }
}

void DecryptBlob(std::uint8_t* blob) {
    if (blob[kBlobSize] == 0) {
        return;
    }
    for (std::size_t i = 0; i < kBlobSize; ++i) {
        blob[i] ^= static_cast<std::uint8_t>(kBlobKey >> ((i & 7) * 8));
    }
    blob[kBlobSize] = 0;
}

void InitBlobText() {
    std::uint8_t* blob = BlobStorage();
    DecryptBlob(blob);
    g_blobText.assign(reinterpret_cast<const char*>(blob));
}

inline constexpr const char* kRecoveredStrings[] = {
    "GlobalMetadata.cpp",
    "GlobalMetadataFileInternals.h",
    "Editor/Data/il2cpp/libil2cpp/vm",
    "typedef struct Il2CppGlobalMetadataHeader",
    "#include \"vm/",
    "(#include \"GlobalMetadataFileInternals\\.h\")",
    "size_t rawHeaderSize;\n",
    "free(rawEncHeader);\n",
    "rawHeader[9] ^= 39; rawHeader[5] ^= 89;\n",
    "s_GlobalMetadataHeader = (const ",
    "*)rawHeader;\n",
    "*)s_GlobalMetadata;",
    "(void *\\* *s_GlobalMetadata;)",
    "(const char*)stringLiteralData_M",
    "$1\nfree(stringLiteralData_M);\nfree(strings_M);",
    "IL2CPP_ASSERT\\(.*\\);",
    "Assert\\(.*\\);",
    "($1 + 484)",
    "$1\n#include <fstream>\n#include <sys/stat.h>",
    "S_O(\"version.dll\")",
    "\treturn true;\n",
    "TypeDefinitionIndex typeStart;",
    "TypeDefinitionIndex exportedTypeStart;",
    "CustomAttributeIndex customAttributeStart;",
    "const Il2CppImage* image;",
    "MethodIndex entryPointIndex;",
    "static Il2CppClass** s_TypeInfoTable = NULL;",
    "static void* s_GlobalMetadata;",
    "static int32_t s_MetadataImagesCount = 0;",
    "static const Il2CppGlobalMetadataHeader*",
    "static const Il2CppGenericMethod**",
    "static Il2CppString**",
    "Wrong/invalid editor path (21)",
    "Wrong/invalid editor path (22)",
    "Invalid encryption key (only ASCII) (2)",
    "Wrong/invalid editor path (23)",
    "Wrong/invalid editor path (24)",
    "Out of memory",
    "Wrong/invalid editor path (11)",
    "Wrong/invalid editor path (12)",
    "\\s*\\{([^}]+)\\}\\s*",
    "typedef\\s+struct\\s+",
};

}  // namespace mfuscator

MF_EXPORT void FreeVersionStr(char* text) {
    ::operator delete(text);
}

MF_EXPORT char* GetVersion() {
    char local[6] = {};
    std::memcpy(local, mfuscator::kVersionText, 5);
    char* result = static_cast<char*>(::operator new(6, std::nothrow));
    if (result) {
        std::memset(result, 0, 6);
        std::strcpy(result, local);
    }
    return result;
}

MF_EXPORT void SetDebugCallback(void* callback) {
    mfuscator::g_debugCallback = callback;
}

MF_EXPORT void ResetDebugCallback() {
    mfuscator::g_debugCallback = nullptr;
}

MF_EXPORT void Prepare(const char* first, const char* second, bool flag) {
    std::string a(second);
    std::string b(first);
    mfuscator::PrepareImpl(b, a, flag);
}

MF_EXPORT void Modify(const char* first, const char* second, const char* third) {
    std::string c(third);
    std::string b(second);
    std::string a(first);
    mfuscator::ModifyImpl(a, b, c);
}

MF_EXPORT bool Restore(const char* first) {
    std::string a(first);
    return mfuscator::RestoreImpl(a);
}
