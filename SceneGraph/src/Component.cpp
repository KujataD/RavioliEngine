#include "SceneGraph/Component.h"

#include "Core/Assert.h"
#include "SceneGraph/GameObject.h"
#include "SceneGraph/Scene.h"

namespace Ravioli {

Scene* Component::GetScene() const {
	// コンストラクタではまだ付いていないので、Start以降で呼ぶ。
	RAVIOLI_ASSERT(owner_ != nullptr);
	return owner_->GetScene();
}

void* Component::FindService(std::type_index type) const {
	ServiceRegistry* services = GetScene()->GetServices();
	RAVIOLI_ASSERT(services != nullptr);

	// 見つからないのは、そのモジュールをModuleHubに入れ忘れたとき。
	void* service = services->Get(type);
	RAVIOLI_ASSERT(service != nullptr);
	return service;
}

} // namespace Ravioli
