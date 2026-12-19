#pragma once

#include <map>
#include <type_traits>
#include <typeindex>

namespace Ravioli {

/// <summary>
/// モジュールが他のモジュールを窓口の型で受け取るための登録簿。
/// </summary>
class ServiceRegistry {
public:
	/// <summary>
	/// 窓口の型を付けてサービスを登録し、Register<ITime>(this)のように型を必ず書く。
	/// </summary>
	template<typename T> void Register(std::type_identity_t<T>* service) {
		// 型を書き忘れるとモジュール自身の型で入ってしまうので、type_identity_tで推測を止める。
		Register(typeid(T), service);
	}

	/// <summary>
	/// ITimeなどのサービスを型で受け取り、登録されていなければnullptrを返す。
	/// </summary>
	template<typename T> T* Get() {
		// Registerの引数でT*になってから入っているので、そのままT*に戻せる。
		return static_cast<T*>(Get(typeid(T)));
	}

	/// <summary>
	/// 型の情報だけでサービスを受け取り、登録されていなければnullptrを返す。
	/// </summary>
	void* Get(std::type_index type);

private:
	void Register(std::type_index type, void* service);

	// void*はどの型のポインタでも入る。受け取る側で元の型に戻して使う。
	std::map<std::type_index, void*> services_;
};

} // namespace Ravioli
