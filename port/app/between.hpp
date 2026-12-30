// Um quadro entre dois passos do jogo. As peças de um quadro são procuradas no anterior, e cada uma é desenhada no caminho entre os dois lugares. O que
// não estava lá, ou andou demais (a câmera cortou), fica no lugar novo.
#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include "../graphics/gs_mesh.hpp"
#include "gs_commands.hpp"

namespace jlh::app {

class Between {
public:
    // Acha os pares. As duas listas têm de continuar como estão enquanto os pares forem usados. Se `before` foi o `now` da vez anterior, continua igual desde então.
    void match(const CommandList& before, const CommandList& now);
    void clear() { pairs_.clear(), last_ = nullptr; }

    // As peças de `now`, na ordem: chamar uma vez para cada comando que `drawable` aceita. `share`: 0 é o quadro anterior e 1 o novo.
    static bool drawable(const GsCommand& command) { return command.kind == GsCommand::kMesh || (command.kind == GsCommand::kTransfer && command.value <= 1); }
    const gs::MeshMatrix* matrices(size_t index, const GsCommand& mesh, float share);
    const gs::MeshVertex* vertices(size_t index, const GsCommand& mesh, float share);
    const uint8_t* packet(size_t index, const GsCommand& transfer, float share);

    struct Stats {
        uint64_t pieces = 0, paired = 0, cuts = 0;
    } stats;

private:
    struct Piece {
        const GsCommand* command;
        uint64_t key;
        float x, y;     // na tela, em pixels do GS
        bool placed;    // está à frente da câmera (um pacote: tem vértices)
        float width = 0, height = 0;  // só dos pacotes
        bool flat = false;  // uma imagem dos menus ou do painel, toda numa camada do HUD
        bool layer = false;  // um pacote todo numa camada do HUD, venha de onde vier
        int next = -1;  // outra igual
        bool used = false;
    };
    void link(bool byShape);
    int nearest(const Piece& piece, bool sure) const;
    static bool describe(const GsCommand& command, uint32_t& left, Piece& out);

    const CommandList* last_ = nullptr;  // a lista de `new_`
    std::vector<Piece> old_, new_;
    std::vector<int> first_;  // por parte da chave; o tamanho é uma potência de 2
    struct Pair {
        const GsCommand* before = nullptr;
        bool soft = false;  // os vértices também andam
    };
    std::vector<Pair> pairs_;
    size_t resting_ = 0;  // pacotes com par que não se mexem: vão como estão
    std::vector<std::pair<size_t, Piece>> left_;  // malhas de `now` sem par exato
    std::vector<gs::MeshVertex> vertices_;
    std::vector<gs::MeshMatrix> matrices_;
    std::vector<uint8_t> bytes_;
};

// Os vértices de um pacote do GIF no caminho entre os de dois pacotes. False se eles não têm a mesma forma, ou se um vértice andou demais. `out` pode ser nulo.
// `moved`: algum andou. `still`: as texturas precisam estar no mesmo lugar (as imagens dos menus e do painel).
bool blendPacket(const uint8_t* before, const uint8_t* now, size_t size, float share, bool still, uint8_t* out, bool* moved = nullptr);

}  // namespace jlh::app
