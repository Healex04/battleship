#include "AIStrategy.hpp"

namespace {
bool isUnshotCell(CellState state) {
    return state == CellState::Empty || state == CellState::Ship;
}
} // namespace

RandomAI::RandomAI(unsigned int seed) : rng_(seed) {}

Coordinate RandomAI::chooseTarget(const Board& opponentBoard) {
    int size = opponentBoard.getSize();
    std::vector<Coordinate> candidates;

    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (isUnshotCell(opponentBoard.getCell(r, c))) {
                candidates.push_back({r, c});
            }
        }
    }

    if (candidates.empty()) {
        return {-1, -1};
    }

    std::uniform_int_distribution<size_t> dist(0, candidates.size() - 1);
    return candidates[dist(rng_)];
}

std::string RandomAI::getName() const {
    return "Random AI (Easy)";
}

HuntAndTargetAI::HuntAndTargetAI(unsigned int seed) : rng_(seed) {}

Coordinate HuntAndTargetAI::pickRandomUnshot(const Board& opponentBoard) {
    int size = opponentBoard.getSize();
    std::vector<Coordinate> candidates;

    for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (isUnshotCell(opponentBoard.getCell(r, c))) {
                candidates.push_back({r, c});
            }
        }
    }

    if (candidates.empty()) {
        return {-1, -1};
    }

    std::uniform_int_distribution<size_t> dist(0, candidates.size() - 1);
    return candidates[dist(rng_)];
}

Coordinate HuntAndTargetAI::chooseTarget(const Board& opponentBoard) {
    int size = opponentBoard.getSize();

    while (!targetQueue_.empty()) {
        Coordinate next = targetQueue_.back();
        targetQueue_.pop_back();

        if (next.row >= 0 && next.row < size && next.col >= 0 && next.col < size) {
            if (isUnshotCell(opponentBoard.getCell(next.row, next.col))) {
                return next;
            }
        }
    }

    return pickRandomUnshot(opponentBoard);
}

void HuntAndTargetAI::notifyShotResult(Coordinate target, ShotResult result) {
    if (result == ShotResult::Hit) {
        targetQueue_.push_back({target.row - 1, target.col});
        targetQueue_.push_back({target.row + 1, target.col});
        targetQueue_.push_back({target.row, target.col - 1});
        targetQueue_.push_back({target.row, target.col + 1});
    } else if (result == ShotResult::Sunk) {
        // Ships cannot touch, so remaining adjacent candidates are guaranteed empty
        targetQueue_.clear();
    }
}

std::string HuntAndTargetAI::getName() const {
    return "Hunt & Target AI (Hard)";
}