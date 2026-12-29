#ifndef OBSTACLE_MANAGER_H_
#define OBSTACLE_MANAGER_H_

#include <vector>
#include "Obstacle.h"


class CourseManager;

class ObstacleManager
{
private:
    // “Ç‚İ‚ñ‚¾áŠQ•¨ƒ‚ƒfƒ‹‚Ìƒnƒ“ƒhƒ‹
    int modelHandle = -1;

    // ŠÇ—‚µ‚Ä‚¢‚éáŠQ•¨‚Ì”z—ñ
    std::vector<Obstacle> obstacles;

    // Ÿ‚ÌáŠQ•¨‚ğ¶¬‚·‚éˆÊ’u 
    float nextSpawnZ = 100.0f;

    // áŠQ•¨‚ğ¶¬‚·‚éŠÔŠu 
    static constexpr float SPAWN_INTERVAL = 50.0f;

public:

    // áŠQ•¨ƒ‚ƒfƒ‹‚Ì“Ç‚İ‚İ
    bool LoadModel();

    // áŠQ•¨ƒ‚ƒfƒ‹‚Ì‰ğ•ú
    void ReleaseModel();

    // áŠQ•¨‚ğ¶¬ 
    void SpawnObstacle(
        float courseZ,
        const CourseManager& courseManager
    );

    // áŠQ•¨‚Ì©“®¶¬‚ğXV 
    void Update(
        float playerCourseZ,
        const CourseManager& courseManager
    );

    // áŠQ•¨‚Ì¶¬ÄŠJˆÊ’u‚ğİ’è 
    void ResetSpawnPosition(float playerCourseZ);

    // ƒvƒŒƒCƒ„[‚ÌŒã•û‚É‚ ‚éáŠQ•¨‚ğíœ
    void RemovePassedObstacles(float playerZ);

    // áŠQ•¨‚¾‚¯‚ğ‘Síœ 
    void Clear();

    // áŠQ•¨‚ğ‰Šúó‘Ô‚É–ß‚·
    void Reset();

    // áŠQ•¨‚ÌŒÂ”‚ğæ“¾
    int GetCount() const;

    // w’è‚µ‚½”Ô†‚ÌáŠQ•¨‚ğæ“¾
    Obstacle& GetObstacle(int index);

    // áŠQ•¨‚ğ‚·‚×‚Ä•`‰æ
    void DrawAll();
};

#endif
