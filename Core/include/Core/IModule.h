#pragma once

#include "Core/FrameLoop.h"
#include "Core/ServiceRegistry.h"

#include <typeindex>
#include <vector>

namespace Ravioli {

/// <summary>
/// ModuleHubに組み込める機能のまとまりで、各モジュールはこれを継承する。
/// </summary>
class IModule {
public:
	virtual ~IModule() = default;

	/// <summary>
	/// Startupで登録するサービスの窓口の型を返す。
	/// </summary>
	virtual std::vector<std::type_index> GetProvidedServices() {
		return {};
	}

	/// <summary>
	/// Startupで受け取るサービスの窓口の型を返し、ModuleHubはこれを見て起動の順番を決める。
	/// </summary>
	virtual std::vector<std::type_index> GetRequiredServices() {
		return {};
	}

	/// <summary>
	/// 起動時に1回呼ばれ、サービスとフレームの段階への登録をする。
	/// </summary>
	virtual void Startup(ServiceRegistry& services, FrameLoop& frameLoop) = 0;

	/// <summary>
	/// 全モジュールの起動とゲームの準備が終わった後に1回呼ばれる。
	/// </summary>
	virtual void Prepare() {}

	/// <summary>
	/// 終了時に1回呼ばれる。
	/// </summary>
	virtual void Shutdown() {}
};

} // namespace Ravioli
