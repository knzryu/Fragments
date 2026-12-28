#include "CourseRenderer.h"
#include "DxLib.h"

#include <cmath>
#include <vector>

// 道路を描画する 
void CourseRenderer::Draw(
    const CourseManager& courseManager,
    float playerCourseZ
) const
{
    // コースの制御点を取得 
    const std::vector<CoursePoint>& points =
        courseManager.GetControlPoints();

    // スプライン補間に必要な制御点がなければ描画しない 
    if (points.size() < 4)
    {
        return;
    }

    // 道路の設定 
    const float roadWidth = 10.0f;
    const float roadHeight = 0.01f;
    const float segmentLength = 2.0f;

    const int roadColor = GetColor(80, 80, 80);

    // スプラインが正常に計算できる範囲 
    float minCourseZ = points[1].z;
    float maxCourseZ = points[points.size() - 2].z;

    // 道路の描画範囲 
    float startZ = floorf(
        (playerCourseZ - 100.0f) / segmentLength
    ) * segmentLength;

    float endZ = playerCourseZ + 200.0f;

    // 有効な範囲に制限 
    if (startZ < minCourseZ)
    {
        startZ = minCourseZ;
    }

    if (endZ > maxCourseZ)
    {
        endZ = maxCourseZ;
    }

    // Z方向に一定間隔で道路を分割 
    for (float z = startZ; z < endZ; z += segmentLength)
    {
        float nextZ = z + segmentLength;

        // 描画範囲を超えないように制限 
        if (nextZ > endZ)
        {
            nextZ = endZ;
        }

        // 手前側と奥側のコース中心を取得 
        CoursePoint centerNear = courseManager.GetPosition(z);
        CoursePoint centerFar = courseManager.GetPosition(nextZ);

        // それぞれの地点の右方向を取得 
        CoursePoint rightNear = courseManager.GetRight(z);
        CoursePoint rightFar = courseManager.GetRight(nextZ);

        // 手前側の左端 
        VECTOR leftNear = VGet(
            centerNear.x - rightNear.x * roadWidth,
            roadHeight,
            centerNear.z - rightNear.z * roadWidth
        );

        // 手前側の右端 
        VECTOR rightNearPos = VGet(
            centerNear.x + rightNear.x * roadWidth,
            roadHeight,
            centerNear.z + rightNear.z * roadWidth
        );

        // 奥側の左端 
        VECTOR leftFar = VGet(
            centerFar.x - rightFar.x * roadWidth,
            roadHeight,
            centerFar.z - rightFar.z * roadWidth
        );

        // 奥側の右端 
        VECTOR rightFarPos = VGet(
            centerFar.x + rightFar.x * roadWidth,
            roadHeight,
            centerFar.z + rightFar.z * roadWidth
        );

        // 三角形その1 
        DrawTriangle3D(
            leftNear,
            rightNearPos,
            leftFar,
            roadColor,
            TRUE
        );

        // 三角形その2 
        DrawTriangle3D(
            rightNearPos,
            rightFarPos,
            leftFar,
            roadColor,
            TRUE
        );

        // 道路の左右にネオンラインを描画 
        DrawLine3D(leftNear, leftFar, GetColor(0, 255, 255));
        DrawLine3D(rightNearPos, rightFarPos, GetColor(0, 255, 255));
    }
}