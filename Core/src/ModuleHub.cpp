#include "Core/ModuleHub.h"

#include "Core/Assert.h"

#include <cstdio>
#include <set>

namespace Ravioli {

/// <summary>
/// 必要なサービスがすべてそろっていればtrueを返す。
/// </summary>
static bool HasAllRequiredServices(IModule* module, const std::set<std::type_index>& availableServices) {
	for (const std::type_index& requiredService : module->GetRequiredServices()) {
		if (availableServices.count(requiredService) == 0) {
			return false;
		}
	}
	return true;
}

/// <summary>
/// 起動できないモジュールが待っているサービスの型をコンソールに出す。
/// </summary>
static void PrintMissingServices(const std::vector<IModule*>& waitingModules, const std::set<std::type_index>& availableServices) {
	for (IModule* waitingModule : waitingModules) {
		for (const std::type_index& requiredService : waitingModule->GetRequiredServices()) {
			if (availableServices.count(requiredService) == 0) {
				printf("サービスが足りないか循環しています: %s\n", requiredService.name());
			}
		}
	}
}

void ModuleHub::Add(IModule* addedModule) {
	RAVIOLI_ASSERT(addedModule != nullptr);

	modules_.push_back(addedModule);
}

void ModuleHub::SetSetup(std::function<void(ServiceRegistry&)> setup) {
	setup_ = setup;
}

void ModuleHub::SortModulesByDependency() {
	std::vector<IModule*> sortedModules;
	std::vector<IModule*> waitingModules = modules_;
	std::set<std::type_index> availableServices;

	while (!waitingModules.empty()) {
		// 追加した順に見るので、依存がないもの同士の順番は毎回同じになる。
		int readyIndex = -1;
		for (int i = 0; i < static_cast<int>(waitingModules.size()); i++) {
			if (HasAllRequiredServices(waitingModules[i], availableServices)) {
				readyIndex = i;
				break;
			}
		}

		if (readyIndex < 0) {
			PrintMissingServices(waitingModules, availableServices);
			RAVIOLI_ASSERT(readyIndex >= 0);

			// アサートが消えるReleaseでも、配列の外を読まずに終了する。
			ExitAfterAssertFailure();
		}

		IModule* readyModule = waitingModules[readyIndex];
		sortedModules.push_back(readyModule);
		waitingModules.erase(waitingModules.begin() + readyIndex);

		for (const std::type_index& providedService : readyModule->GetProvidedServices()) {
			availableServices.insert(providedService);
		}
	}

	modules_ = sortedModules;
}

void ModuleHub::Run() {
	SortModulesByDependency();

	// 全モジュールの初期化
	for (IModule* addedModule : modules_) {
		addedModule->Startup(services_, frameLoop_);
	}

	// ゲームの準備
	if (setup_) {
		setup_(services_);
	}

	// モジュールごとの最後の準備
	for (IModule* addedModule : modules_) {
		addedModule->Prepare();
	}

	// メインループ
	frameLoop_.Run();

	// 後から起動したモジュールほど他に頼っているので、先に終了する。
	for (int i = static_cast<int>(modules_.size()) - 1; i >= 0; i--) {
		modules_[i]->Shutdown();
	}
}

} // namespace Ravioli
