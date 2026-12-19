#pragma once

#include "Ravioli.h"

#include <functional>

/// <summary>
/// 起動時に出すエンジンのロゴのシーンで、外枠が回りながら現れ、終わるかボタンで飛ばされたら知らせる。
/// </summary>
class StartupLogo {
public:
	/// <summary>
	/// 画像は起動時に1回だけGPUへ送られるので、シーンを組む前のここで読む。
	/// </summary>
	StartupLogo(Ravioli::IAssetLibrary* assets, Ravioli::IInputActions* inputActions);

	/// <summary>
	/// 空のシーンにロゴの物を置き、ロゴが終わったらonFinishedを1回呼ぶ。
	/// </summary>
	void Build(Ravioli::Scene* scene, std::function<void()> onFinished);

private:
	Ravioli::TextureHandle whiteTexture_;
	Ravioli::TextureHandle outlineTexture_;
	Ravioli::TextureHandle arcTexture_;
	Ravioli::TextureHandle titleTexture_;
};
