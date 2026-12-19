#include "Input.h"

#include "Core/Assert.h"

namespace Ravioli {

std::vector<std::type_index> Input::GetProvidedServices() {
	return { typeid(IInputActions) };
}

std::vector<std::type_index> Input::GetRequiredServices() {
	return { typeid(IWindow) };
}

void Input::Startup(ServiceRegistry& services, FrameLoop& frameLoop) {
	window_ = services.Get<IWindow>();
	RAVIOLI_ASSERT(window_ != nullptr);

	services.Register<IInputActions>(&actions_);

	// Windowより後に起動するので、同じ段階でもメッセージを処理した後の状態を読める。
	frameLoop.Register(kBeginFrame, [this]() {
		actions_.Update(devices_.Read(window_->GetNativeHandle()));
	});
}

} // namespace Ravioli
