#include "Streamer.h"

namespace sa {

bool Streamer::RequestOne(int id, uint8_t flags) {
    StreamingInfo *si = m_w.store.At(id);
    if (!si || !si->HasCdPosAndSize()) return false;
    si->flags |= flags;
    if (si->loadState == LoadState::NotLoaded) {
        si->loadState = LoadState::Requested;
        m_queue.push_back(id);
    }
    return true;
}

bool Streamer::Request(int id, uint8_t flags) {
    if (ClassifyStreamId(id) == StreamKind::Model) {
        // Queue the model's texture dictionary chain first so callbacks can safely
        // create materials before the model resource is processed.
        int txd = m_w.ModelTxdId(id);
        for (int depth = 0; txd >= 0 && depth < 32; ++depth) {
            RequestOne(txd, flags);
            const int parent = m_w.TxdParentId(txd);
            if (parent == txd) break;
            txd = parent;
        }
    }
    return RequestOne(id, flags);
}

int Streamer::Process(int maxLoads) {
    int loaded = 0;
    while (loaded < maxLoads && !m_queue.empty()) {
        const int id = m_queue.front();
        m_queue.pop_front();
        StreamingInfo *si = m_w.store.At(id);
        if (!si || si->loadState != LoadState::Requested) continue;
        si->loadState = LoadState::Reading;
        ImgEntry entry{si->cdOffset, static_cast<uint16_t>(si->cdSize), 0, ""};
        std::vector<uint8_t> bytes;
        if (si->imgId >= m_w.archives.size() || !m_w.archives[si->imgId].Read(entry, bytes)) {
            si->loadState = LoadState::NotLoaded;
            continue;
        }
        m_bytes += bytes.size();
        si->loadState = LoadState::Loaded;
        auto &slot = m_data[id] = std::move(bytes);
        if (m_onLoaded) m_onLoaded(id, slot);
        ++loaded;
    }
    return loaded;
}

bool Streamer::Remove(int id) {
    StreamingInfo *si = m_w.store.At(id);
    auto it = m_data.find(id);
    if (!si || it == m_data.end()) return false;
    if (si->flags & (STREAMING_GAME_REQUIRED | STREAMING_MISSION_REQUIRED | STREAMING_KEEP_IN_MEMORY)) return false;
    m_bytes -= it->second.size();
    m_data.erase(it);
    si->loadState = LoadState::NotLoaded;
    return true;
}

const std::vector<uint8_t> *Streamer::Data(int id) const {
    auto it = m_data.find(id);
    return it == m_data.end() ? nullptr : &it->second;
}

} // namespace sa
