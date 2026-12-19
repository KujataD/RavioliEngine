#include "StartupLogo.h"

#include "Interface/IGpu.h"

#include <algorithm>
#include <cmath>

using namespace Ravioli;

// ロゴを飛ばすアクションの名前。
static const char* const kSkipAction = "SkipStartupLogo";

/// <summary>
/// 起動画面
/// </summary>
class StartupLogoAnimation : public Component {
public:
	/// <summary>
	/// 動かす画像。
	/// </summary>
	struct Sprites {
		SpriteRenderer* background = nullptr;
		SpriteRenderer* outline = nullptr;
		SpriteRenderer* arc = nullptr;
		SpriteRenderer* title = nullptr;
		SpriteRenderer* cover = nullptr;
	};

	StartupLogoAnimation(const Sprites& sprites, std::function<void()> onFinished) {
		sprites_ = sprites;
		onFinished_ = onFinished;
	}

	void Start() override {
		time_ = GetService<ITime>();
		gpu_ = GetService<IGpu>();
		inputActions_ = GetService<IInputActions>();

		// 最初のフレームに、動かす前の画像が出ないようにする。
		Apply();
	}

	void Update() override {
		if (isFinished_) {
			return;
		}

		elapsedSeconds_ += time_->GetUnscaledDeltaTime();

		// 飛ばすときも、暗くしてから次へ移る。
		if (inputActions_->IsPressed(kSkipAction)) {
			elapsedSeconds_ = (std::max)(elapsedSeconds_, kCoverStart);
		}

		Apply();

		if (elapsedSeconds_ >= kCoverStart + kCoverSeconds) {
			isFinished_ = true;
			onFinished_();
		}
	}

private:
	// 各動きの始まりと長さで、単位は秒。
	static constexpr float kOutlineSeconds = 1.0f;
	static constexpr float kOutlineFadeSeconds = 0.2f;
	static constexpr float kArcStart = 0.8f;
	static constexpr float kArcSeconds = 0.5f;
	static constexpr float kArcFadeSeconds = 0.13f;
	static constexpr float kTitleStart = 1.2f;
	static constexpr float kTitleSeconds = 0.5f;
	static constexpr float kCoverStart = 2.7f;
	static constexpr float kCoverSeconds = 0.3f;

	// 外枠の始まりの向き（ラジアン）と大きさ。
	static constexpr float kOutlineStartRotation = -4.712389f;
	static constexpr float kOutlineStartScale = 0.4f;

	// ここから下の位置と大きさは、高さ1080の画面でのピクセルで、位置は画面の中心から測る。
	static constexpr float kDesignHeight = 1080.0f;
	static constexpr float kLogoSize = 328.0f;
	static inline const Vector2 kLogoTopLeft = {-164.0f, -224.0f};
	static inline const Vector2 kTitleSize = {520.0f, 100.0f};
	static inline const Vector2 kTitleCenter = {-2.0f, 138.0f};
	static constexpr float kTitleRise = 24.0f;

	/// <summary>
	/// startからsecondsの間に0から1へ進む割合を返す。
	/// </summary>
	float GetProgress(float start, float seconds) const { return std::clamp((elapsedSeconds_ - start) / seconds, 0.0f, 1.0f); }

	/// <summary>
	/// 行き過ぎてから戻る動きで大きさを変える。見た目の広がりが一定になるように、面積で補間する。
	/// </summary>
	static float GetPopScale(float startScale, float progress) {
		return std::sqrt((std::max)(0.0f, Easing::EaseLerp(startScale * startScale, 1.0f, progress, Easing::EaseType::OutBack)));
	}

	/// <summary>
	/// ロゴの画像を、画像の中のpivotの点を中心に拡大して置く。
	/// </summary>
	static void PlaceLogo(SpriteRenderer* sprite, float scale, float pixelsPerUnit) {
		sprite->position = {(kLogoTopLeft.x + sprite->pivot.x * kLogoSize) * pixelsPerUnit, (kLogoTopLeft.y + sprite->pivot.y * kLogoSize) * pixelsPerUnit};
		sprite->size = {kLogoSize * scale * pixelsPerUnit, kLogoSize * scale * pixelsPerUnit};
	}

	/// <summary>
	/// 今の経過時間の見た目を、全部の画像に入れる。
	/// </summary>
	void Apply() {
		// ウィンドウの大きさが変わっても同じ配置になるように、毎フレーム画面の高さに合わせる。
		const Vector2 screenSize = {static_cast<float>(gpu_->GetRenderTargetWidth()), static_cast<float>(gpu_->GetRenderTargetHeight())};
		const float pixelsPerUnit = screenSize.y / kDesignHeight;

		sprites_.background->size = screenSize;
		sprites_.cover->size = screenSize;
		sprites_.cover->color.w = GetProgress(kCoverStart, kCoverSeconds);

		const float outlineProgress = GetProgress(0.0f, kOutlineSeconds);
		PlaceLogo(sprites_.outline, GetPopScale(kOutlineStartScale, outlineProgress), pixelsPerUnit);
		sprites_.outline->rotation = Easing::EaseLerp(kOutlineStartRotation, 0.0f, outlineProgress, Easing::EaseType::OutBack);
		sprites_.outline->color.w = GetProgress(0.0f, kOutlineFadeSeconds);

		PlaceLogo(sprites_.arc, GetPopScale(0.0f, GetProgress(kArcStart, kArcSeconds)), pixelsPerUnit);
		sprites_.arc->color.w = GetProgress(kArcStart, kArcFadeSeconds);

		const float titleProgress = Easing::GetEaseCalc(GetProgress(kTitleStart, kTitleSeconds), Easing::EaseType::OutQuad);
		sprites_.title->position = {kTitleCenter.x * pixelsPerUnit, (kTitleCenter.y + kTitleRise * (1.0f - titleProgress)) * pixelsPerUnit};
		sprites_.title->size = {kTitleSize.x * pixelsPerUnit, kTitleSize.y * pixelsPerUnit};
		sprites_.title->color.w = titleProgress;
	}

	Sprites sprites_;
	std::function<void()> onFinished_;
	ITime* time_ = nullptr;
	IGpu* gpu_ = nullptr;
	IInputActions* inputActions_ = nullptr;
	float elapsedSeconds_ = 0.0f;
	bool isFinished_ = false;
};

/// <summary>
/// 画面の中心を基準にする画像を1枚置いて返す。
/// </summary>
static SpriteRenderer* CreateSprite(Scene* scene, TextureHandle texture, const Vector4& color, int sortingOrder) {
	SpriteRenderer* sprite = scene->CreateGameObject()->AddComponent<SpriteRenderer>(texture);
	sprite->anchor = {0.5f, 0.5f};
	sprite->color = color;
	sprite->sortingOrder = sortingOrder;
	return sprite;
}

StartupLogo::StartupLogo(IAssetLibrary* assets, IInputActions* inputActions) {
	whiteTexture_ = assets->GetWhiteTexture();
	outlineTexture_ = assets->LoadTexture("EngineResources/Images/startup_outline.png");
	arcTexture_ = assets->LoadTexture("EngineResources/Images/startup_arc.png");
	titleTexture_ = assets->LoadTexture("EngineResources/Images/startup_title.png");

	inputActions->AddButton(kSkipAction);
	inputActions->BindKey(kSkipAction, Key::Space);
	inputActions->BindKey(kSkipAction, Key::Enter);
	inputActions->BindKey(kSkipAction, Key::Escape);
	inputActions->BindMouseButton(kSkipAction, MouseButton::Left);
	inputActions->BindPadButton(kSkipAction, PadButton::A);
	inputActions->BindPadButton(kSkipAction, PadButton::Start);
}

void StartupLogo::Build(Scene* scene, std::function<void()> onFinished) {
	// スプライトだけの画面でも、カメラがないと描かれない。光は、ないというログを出さないために置く。
	scene->CreateGameObject()->AddComponent<Camera>();
	scene->CreateGameObject()->AddComponent<DirectionalLight>();

	const Vector4 green = {0.0908f, 0.1441f, 0.1095f, 1.0f};
	const Vector4 white = {1.0f, 1.0f, 1.0f, 1.0f};
	const Vector4 black = {0.0f, 0.0f, 0.0f, 0.0f};

	StartupLogoAnimation::Sprites sprites;
	sprites.background = CreateSprite(scene, whiteTexture_, green, 0);
	sprites.outline = CreateSprite(scene, outlineTexture_, white, 1);
	sprites.arc = CreateSprite(scene, arcTexture_, white, 1);
	sprites.title = CreateSprite(scene, titleTexture_, white, 1);
	sprites.cover = CreateSprite(scene, whiteTexture_, black, 2);

	// 1254x1254の画像の中の、外枠と弧の中心。
	sprites.outline->pivot = {623.0f / 1254.0f, 616.0f / 1254.0f};
	sprites.arc->pivot = {621.0f / 1254.0f, 600.0f / 1254.0f};

	scene->CreateGameObject()->AddComponent<StartupLogoAnimation>(sprites, onFinished);
}
