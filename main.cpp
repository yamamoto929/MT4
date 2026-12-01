#include <Novice.h>
#include <cmath>
#ifdef _DEBUG
#include <imgui.h>
#endif

const char kWindowTitle[] = "LE2B_30_ヤマモト_ルナ";
struct Vector2 {
	float x;
	float y;
};

Vector2 operator+(const Vector2& a, const Vector2& b) { return {a.x + b.x, a.y + b.y}; }

Vector2 operator-(const Vector2& a, const Vector2& b) { return {a.x - b.x, a.y - b.y}; }

Vector2 operator*(float s, const Vector2& v) { return {s * v.x, s * v.y}; }
Vector2 Normalize(const Vector2& v) {
	float norm = std::sqrt(v.x * v.x + v.y + v.y) ;
	return {v.x / norm, v.y / norm};
}
Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) {
	float u = 1.0f - t;
	return (u * u) * p0 + (2.0f * u * t) * p1 + (t * t) * p2;
}
Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, float t) { return (2.0f * (1.0f - t)) * (p1 - p0) + (2 * t) * (p2 - p1); }
// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};
	Vector2 p0{200.0f, 570.0f};
	Vector2 p1{800.0f, 70.0f};
	Vector2 p2{1080.0f, 570.0f};
	float t = 0;
	int kRoadSegments = 64;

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
#ifdef _DEBUG
		if (ImGui::Begin("Bezier")) {
			ImGui::SliderFloat("t", &t, 0.0f, 1.0f, "%.3f");
			ImGui::SliderFloat("p1.x", &p1.x, 400.0f, 880.0f);
			ImGui::SliderFloat("p1.y", &p1.y, 20.0f, 570.0f);

			const Vector2 position = Bezier(p0, p1, p2, t);
			const Vector2 tangent = BezierDerivative(p0, p1, p2, t);

			ImGui::Text("B(t) = (%.2f, %.2f)", position.x, position.y);
			ImGui::Text("B'(t) = (%.2f, %.2f)", tangent.x, tangent.y);
		}
		ImGui::End();
#endif
		Vector2 position = Bezier(p0, p1, p2, t);
		Vector2 tangentLine = BezierDerivative(p0, p1, p2, t);
		Vector2 endPoint = position + 120.0f * Normalize(tangentLine);
		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		for (int i = 0; i < kRoadSegments; ++i) {
			float t0= static_cast<float>(i) / static_cast<float>(kRoadSegments);
			float t1 = static_cast<float>(i + 1) / static_cast<float>(kRoadSegments);
			Vector2 c0 = Bezier(p0, p1, p2, t0);
			Vector2 c1 = Bezier(p0, p1, p2, t1);
			Novice::DrawLine(static_cast<int>(c0.x), static_cast<int>(c0.y), static_cast<int>(c1.x), static_cast<int>(c1.y), 0xFFFFFFFF);
		}

		Novice::DrawEllipse(static_cast<int>(position.x), static_cast<int>(position.y), 20, 20,0.0f, 0xFFFFFFFF, kFillModeSolid);
		Novice::DrawLine(static_cast<int>(position.x), static_cast<int>(position.y), static_cast<int>(endPoint.x), static_cast<int>(endPoint.y), 0xFFFFFFFF);
		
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
