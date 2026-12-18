// StaticModel.cpp
#include "StaticModel.h"
#include "raymath.h"
#include <map>
#include <string>

namespace {
    struct Entry {
        Model       model{};
        BoundingBox box{};
        bool        ok = false;
    };
    std::map<std::string, Entry> cache;

    Entry& Get(const char* path) {
        auto it = cache.find(path);
        if (it != cache.end()) return it->second;

        Entry& e = cache[path];                      // file na mile to bhi yaad rakho (ok = false)
        if (!FileExists(path)) {
            TraceLog(LOG_WARNING, "Model nahi mila: %s", path);
            return e;
        }
        e.model = LoadModel(path);
        if (e.model.meshCount == 0) {
            TraceLog(LOG_WARNING, "Model kharab ya khali: %s", path);
            UnloadModel(e.model);
            e.model = Model{};
            return e;
        }
        e.box = GetModelBoundingBox(e.model);
        e.ok  = true;
        TraceLog(LOG_INFO, "Model load hua: %s (unchai %.2f)", path, e.box.max.y - e.box.min.y);
        TraceLog(LOG_INFO, "  dabba x[%.2f %.2f] y[%.2f %.2f] z[%.2f %.2f], meshes=%d vertices=%d",
                 e.box.min.x, e.box.max.x, e.box.min.y, e.box.max.y, e.box.min.z, e.box.max.z,
                 e.model.meshCount, e.model.meshCount > 0 ? e.model.meshes[0].vertexCount : 0);
        return e;
    }
}

bool StaticModel::Draw(const char* path, Vector3 base, float targetHeight, float yawDegrees, Color tint) {
    Entry& e = Get(path);
    if (!e.ok) return false;

    float h = e.box.max.y - e.box.min.y;
    if (h <= 0.0001f) return false;
    float s = targetHeight / h;

    // Model ka neeche ka beech (x, min y, z) origin par laao, ghumao, scale karo, phir base par rakho
    float cx = (e.box.min.x + e.box.max.x) / 2.0f;
    float cz = (e.box.min.z + e.box.max.z) / 2.0f;
    Matrix m = MatrixTranslate(-cx, -e.box.min.y, -cz);
    m = MatrixMultiply(m, MatrixRotateY(yawDegrees * DEG2RAD));
    m = MatrixMultiply(m, MatrixScale(s, s, s));
    m = MatrixMultiply(m, MatrixTranslate(base.x, base.y, base.z));

    Matrix saved = e.model.transform;
    e.model.transform = m;
    DrawModel(e.model, { 0.0f, 0.0f, 0.0f }, 1.0f, tint);
    e.model.transform = saved;
    return true;
}

void StaticModel::UnloadAll() {
    if (IsWindowReady()) {
        for (auto& kv : cache) if (kv.second.ok) UnloadModel(kv.second.model);
    }
    cache.clear();
}