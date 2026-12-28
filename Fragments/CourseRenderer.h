#pragma once

#include "CourseManager.h"

class CourseRenderer
{
public:

    // 道路を描画する
    void Draw(
        const CourseManager& courseManager,
        float playerCourseZ
    ) const;
};