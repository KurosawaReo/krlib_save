/*
   - KR_Camera.cpp - (DxLib)
*/
#include "KR_Camera.h"

//[include] ".cpp"ファイルでのみ使うもの.
#include "KR_App.h"
#include "KR_Calc.h"
#include "../KrLib_cpp/KR_Calc.h"

//KrLib名前空間.
namespace KR
{
	Camera Camera::inst; //実体生成.

	//set.
	void Camera::SetPos(DBL_XY _pos) {
		inst.cameraPos = { _pos.x, _pos.y };
	}
	void Camera::SetAng(ANGLE _ang) {
		inst.cameraAng = _ang.Fix360(); //0～360度に正規化.
	}

	//add.
	void Camera::AddPos(DBL_XY _pos, bool isLocal) {
		//[local] 角度を考慮して加算.
		if (isLocal) {
			const DBL_XY vec  = ANGLE(inst.cameraAng - 90).Vector();
			const double dist = (DBL_XY(0, 0) - _pos).Dist();
			inst.cameraPos.x += vec.x * dist;
			inst.cameraPos.y += vec.y * dist;
		}
		//[world] 角度を考慮せず加算.
		else {
			inst.cameraPos.x += _pos.x;
			inst.cameraPos.y += _pos.y;
		}
	}
	void Camera::AddAng(ANGLE _ang) {
		inst.cameraAng = ANGLE(inst.cameraAng + _ang).Fix360(); //0～360度に正規化.
	}
}