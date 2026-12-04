#include "helper.hpp"

// Shared palette values used consistently by every game screen.
Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};
Color blue = {35, 90, 160, 255};
Color red = {185, 35, 35, 255};
Color white = WHITE;

// Stores the previous timer trigger so updates are time-based rather than frame-based.
double lastUpdateTime = 0;

// Search every snake segment because a valid grid position must be snake-free.
bool elementInDeck(Vector2 element, std::deque<Vector2> deque){
    for(unsigned int i = 0; i < deque.size(); i++){
        if(Vector2Equals(deque[i], element)){
            return true;
        }
    }
    return false;
}

// Compare elapsed time against the requested interval before resetting the timer.
bool eventTriggered(double interval){
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        // Resynchronizing here makes repeated triggers occur at interval boundaries.
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

