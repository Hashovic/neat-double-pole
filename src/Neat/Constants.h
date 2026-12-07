#pragma once

constexpr int POP_SIZE = 150;
constexpr int PENALTY_SIZE = 100;

// ==== Mappings ====
constexpr float ANGLE_MAP = 0.628f;
constexpr float POS_MAP = 2.4f;
constexpr float VEL_MAP = 4.0f;
constexpr float ANG_VEL_MAP = 8.0f;
constexpr float FORCE_MAP = 10.0f;

// ==== Mutations ====
constexpr float CONNECTION_MUTATION = 0.8f;
constexpr float UNIFORM_PERTURB = 0.8f;
constexpr float UNIFORM_RANGE = 1.0f;
constexpr float NEW_LINK = 0.05f;
constexpr float NEW_NODE = 0.03f;

// ==== Speciation ====
constexpr int CONN_THRESHOLD = 20;
constexpr float C1 = 1.0f;
constexpr float C2 = 1.0f;
constexpr float C3 = 0.4f;
constexpr float COMP_THRESHOLD = 3.0f;
constexpr float CULL_PERCENT = 0.8f;

// ==== Fitness ====
constexpr int ROUNDS_NO_IMPROVEMENT = 15;

// ==== Crossover ====
constexpr float DISABLED_CHANCE = 0.75f;
constexpr float NON_CROSSOVER_CHANCE = 0.25f;
