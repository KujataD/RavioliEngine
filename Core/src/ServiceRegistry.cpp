#include "Core/ServiceRegistry.h"

#include "Core/Assert.h"

#include <cstdio>

namespace Ravioli {

void ServiceRegistry::Register(std::type_index type, void* service) {
	RAVIOLI_ASSERT(service != nullptr);
	RAVIOLI_ASSERT(services_.count(type) == 0);

	services_[type] = service;
}

void* ServiceRegistry::Get(std::type_index type) {
	if (services_.count(type) == 0) {
		printf("サービスが登録されていません: %s\n", type.name());
		return nullptr;
	}
	return services_[type];
}

} // namespace Ravioli
