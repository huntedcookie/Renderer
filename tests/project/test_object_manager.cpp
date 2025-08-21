#define CATCH_CONFIG_MAIN
#include "project/action_manager.hpp"
#include <catch2/catch_test_macros.hpp>

// TEST_CASE("ActionManager processes mouse movement correctly", "[ActionManager]") {
// 	// Set up
// 	Camera camera(
// 			glm::vec3(0.0f),			 // position
// 			glm::vec3(0.0f, 1.0f, 0.0f), // up
// 			90.0f,						 // yaw
// 			0.0f,						 // pitch
// 			0.1f,						 // sensitivity
// 			5.0f						 // movement speed
// 	);

// 	ActionManager actionManager;

// 	SECTION("First mouse movement initializes lastX and lastY") {
// 		actionManager.onMouseMove(nullptr, 400.0, 300.0, &camera);

// 		// After first movement, yaw/pitch should not change (only initializes)
// 		REQUIRE(camera.getYaw() == Approx(90.0f));
// 		REQUIRE(camera.getPitch() == Approx(0.0f));
// 	}

// 	SECTION("Subsequent mouse movement updates yaw and pitch") {
// 		// First call initializes
// 		actionManager.onMouseMove(nullptr, 400.0, 300.0, &camera);

// 		// Second call should cause actual movement
// 		actionManager.onMouseMove(nullptr, 410.0, 290.0, &camera); // Mouse moved right 10, up 10

// 		// Expected offsets: 10 * sensitivity = 1.0
// 		REQUIRE(camera.getYaw() == Approx(91.0f));	// 90 + 1.0
// 		REQUIRE(camera.getPitch() == Approx(1.0f)); // 0 + 1.0
// 	}
// }
