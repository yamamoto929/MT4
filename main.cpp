#include <Novice.h>
#include <cmath>

#ifdef USE_IMGUI
#include <imgui.h>
#endif

const char kWindowTitle[] = "LE2B_30_ヤマモト_ルナ";
struct Vector2 {
	float x;
	float y;
};
Vector2 operator*(const Vector2& v, float s) { return {v.x * s, v.y * s}; }
Vector2 operator+(const Vector2& v1, const Vector2& v2) { return {v1.x + v2.x, v1.y + v2.y}; }
Vector2 operator-(const Vector2& v1, const Vector2& v2) { return {v1.x - v2.x, v1.y - v2.y}; }
float f(float x) { return 0.125f * x * x * x + 0.25f * x * x; }
float fPrime(float x) { return 0.375f * x * x + 0.5f * x; }
Vector2 Normalize(const Vector2& v) {
	if (v.x == 0.0f && v.y == 0.0f) {
		return Vector2{0.0f, 0.0f};
	}
	float norm = std::sqrt(v.x * v.x + v.y * v.y);
	return Vector2{v.x / norm, v.y / norm};
}


Vector2 WorldToScreen(const Vector2& position) {
	const float kPixelsPerMeter = 240.0f;
	return {400.0f + position.x * kPixelsPerMeter, 640.0f - position.y * kPixelsPerMeter};
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	float x = 0;
	const float kBodyHalfLength = 0.15f;

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		if (keys[DIK_A]) {
			x -= 1.0f / 60.0f;	
		} else if (keys[DIK_D]) {
			x += 1.0f / 60.0f;
		}

		if (x < 0.0f) {
			x = 0.0f;
		} else if (x > 2.0f) {
			x = 2.0f;
		}
		Vector2 position{x, f(x)};
		float slope = fPrime(x);
		Vector2 forward = Normalize({1.0f, slope});
		Vector2 back = position - forward * kBodyHalfLength;
		Vector2 front = position + forward * kBodyHalfLength;
		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		Novice::DrawLine(-2000, 640, 2000, 640, 0xFFFFFFFF);
		const int kRampSegments = 200;
		const float kRampEndX = 2.0f;
		Vector2 previousPoint = WorldToScreen({0.0f, f(0.0f)});
		for (int i = 0; i <= kRampSegments; ++i) {
			float rampX = kRampEndX * static_cast<float>(i) / static_cast<float>(kRampSegments);
			Vector2 point = WorldToScreen({rampX, f(rampX)});
			Novice::DrawLine(
			    static_cast<int>(previousPoint.x), static_cast<int>(previousPoint.y),
			    static_cast<int>(point.x), static_cast<int>(point.y), 0xFFFFFFFF);
			previousPoint = point;
		}
		Vector2 sBack = WorldToScreen(back);
		Vector2 sFront = WorldToScreen(front);
		Novice::DrawEllipse(static_cast<int>(sBack.x), static_cast<int>(sBack.y), 10, 10, 0.0f, 0x0000FFFF, kFillModeSolid);
		Novice::DrawEllipse(static_cast<int>(sFront.x), static_cast<int>(sFront.y), 10, 10, 0.0f, 0x0000FFFF, kFillModeSolid);
		Novice::DrawLine(static_cast<int>(sBack.x), static_cast<int>(sBack.y), static_cast<int>(sFront.x), static_cast<int>(sFront.y), 0x0000FFFF);
#ifdef USE_IMGUI
		if (ImGui::Begin("Bike")) {
			ImGui::Text("x = %.3f m", x);
			ImGui::Text("f'(x) = %.3f", slope);
			ImGui::Text("Forward = (%.3f, %.3f)", forward.x, forward.y);
		}
		ImGui::End();
#endif

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
