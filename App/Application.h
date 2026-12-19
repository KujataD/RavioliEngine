#pragma once

#include "Asset/Asset.h"
#include "Audio/Audio.h"
#include "Console/Console.h"
#include "Core/ModuleHub.h"
#include "Core/ServiceRegistry.h"
#include "DemoScene.h"
#include "Effects/Effects.h"
#include "Gpu/Gpu.h"
#include "ImGuiModule/ImGuiModule.h"
#include "Input/Input.h"
#include "LineRendering/LineRendering.h"
#include "ParticleRendering/ParticleRendering.h"
#include "Physics/Physics.h"
#include "Renderer/Renderer.h"
#include "SceneRunner/SceneRunner.h"
#include "StartupLogo.h"
#include "Time/Time.h"
#include "Window/Window.h"

#include <memory>

/// <summary>
/// エンジンのモジュールを並べてつなぎ、デモのシーンを動かしてウィンドウが閉じるまで動かす。
/// </summary>
class Application {
public:
	Application();

	/// <summary>
	/// ウィンドウが閉じるか終了が頼まれるまで、毎フレームの処理を回す。
	/// </summary>
	void Run();

private:
	// ウィンドウの題と、中の大きさで、単位はピクセル。
	static constexpr const wchar_t* kWindowTitle = L"LE2B_03_オオツカ_ダイチ";
	static constexpr int kWindowWidth = 1280;
	static constexpr int kWindowHeight = 720;

	/// <summary>
	/// Assetなどの起動が終わった後に呼ばれ、シーンを登録して最初のシーンを選ぶ。
	/// </summary>
	void BuildScene(Ravioli::ServiceRegistry& services);

	Ravioli::ModuleHub hub_;

	// モジュール群
	Ravioli::Time time_;
	Ravioli::Window window_;
	Ravioli::Input input_;
	Ravioli::Gpu gpu_;
	Ravioli::Asset asset_;
	Ravioli::Audio audio_;
	Ravioli::Renderer renderer_;
	Ravioli::LineRendering lineRendering_;
	Ravioli::ParticleRendering particleRendering_;
	Ravioli::Effects effects_;
	Ravioli::ImGuiModule imguiModule_;
	Ravioli::SceneRunner sceneRunner_;
	Ravioli::Physics physics_;
	Ravioli::Console console_;

	std::unique_ptr<StartupLogo> startupLogo_;
	std::unique_ptr<DemoScene> demoScene_;
};
