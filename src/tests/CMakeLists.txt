#
# This file is part of Project SkyFire https://www.projectskyfire.org.
# See COPYRIGHT file for Copyright information
#

add_executable(cinematic_camera_model_tests CinematicCameraModelTests.cpp)
add_executable(pandaren_faction_choice_tests PandarenFactionChoiceTests.cpp)
target_include_directories(pandaren_faction_choice_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Player)
add_test(NAME pandaren_faction_choice_tests COMMAND pandaren_faction_choice_tests)
add_executable(authnet_realm_presentation_tests AuthnetRealmPresentationTests.cpp)
target_include_directories(authnet_realm_presentation_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/authserver/Authentication
  ${CMAKE_SOURCE_DIR}/src/server/shared
)
add_test(NAME authnet_realm_presentation_tests COMMAND authnet_realm_presentation_tests)
add_executable(quest_reward_display_tests QuestRewardDisplayTests.cpp)
target_include_directories(quest_reward_display_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Quests)
add_test(NAME quest_reward_display_tests COMMAND quest_reward_display_tests)
add_executable(draconic_mending_tests DraconicMendingTests.cpp)
target_include_directories(draconic_mending_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/EasternKingdoms)
add_test(NAME draconic_mending_tests COMMAND draconic_mending_tests)
target_include_directories(cinematic_camera_model_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Cinematic)
add_test(NAME cinematic_camera_model_tests COMMAND cinematic_camera_model_tests)

add_executable(transport_recovery_tests TransportRecoveryTests.cpp)
target_include_directories(transport_recovery_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Transport)
add_test(NAME transport_recovery_tests COMMAND transport_recovery_tests)

add_executable(pvp_team_state_tests PvpTeamStateTests.cpp)
target_include_directories(pvp_team_state_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Battlefield)
add_test(NAME pvp_team_state_tests COMMAND pvp_team_state_tests)

if(TARGET worldserver)
  add_executable(injured_sailor_state_tests InjuredSailorStateTests.cpp)
  target_include_directories(injured_sailor_state_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES> ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
  get_target_property(SAILOR_TEST_LIBRARIES worldserver LINK_LIBRARIES)
  target_link_libraries(injured_sailor_state_tests ${SAILOR_TEST_LIBRARIES})
  add_executable(pei_wu_healer_state_tests PeiWuHealerStateTests.cpp)
  target_include_directories(pei_wu_healer_state_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES> ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
  target_link_libraries(pei_wu_healer_state_tests ${SAILOR_TEST_LIBRARIES})
  add_test(NAME pei_wu_healer_state_tests COMMAND pei_wu_healer_state_tests)
  set_tests_properties(pei_wu_healer_state_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  add_test(NAME injured_sailor_state_tests COMMAND injured_sailor_state_tests)
  set_tests_properties(injured_sailor_state_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  if(MSVC)
    skyfire_copy_windows_runtime_dependencies(injured_sailor_state_tests)
    skyfire_copy_windows_runtime_dependencies(pei_wu_healer_state_tests)
  endif()
  add_executable(pvp_script_hooks_tests PvpScriptHooksTests.cpp)
  target_include_directories(pvp_script_hooks_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES>)
  get_target_property(PVP_TEST_LIBRARIES worldserver LINK_LIBRARIES)
  target_link_libraries(pvp_script_hooks_tests ${PVP_TEST_LIBRARIES})
  add_executable(caster_and_summons_target_tests CasterAndSummonsTargetTests.cpp)
  target_include_directories(caster_and_summons_target_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES>)
  target_link_libraries(caster_and_summons_target_tests ${PVP_TEST_LIBRARIES})
  add_test(NAME caster_and_summons_target_tests COMMAND caster_and_summons_target_tests)
  set_tests_properties(caster_and_summons_target_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  add_executable(smooth_flight_spline_tests SmoothFlightSplineTests.cpp)
  target_include_directories(smooth_flight_spline_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES>)
  target_link_libraries(smooth_flight_spline_tests ${PVP_TEST_LIBRARIES})
  add_test(NAME smooth_flight_spline_tests COMMAND smooth_flight_spline_tests)
  set_tests_properties(smooth_flight_spline_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  add_test(NAME pvp_script_hooks_tests COMMAND pvp_script_hooks_tests)
  set_tests_properties(pvp_script_hooks_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  if(MSVC)
    skyfire_copy_windows_runtime_dependencies(caster_and_summons_target_tests)
    skyfire_copy_windows_runtime_dependencies(pvp_script_hooks_tests)
    skyfire_copy_windows_runtime_dependencies(smooth_flight_spline_tests)
  endif()
endif()

add_executable(database_queue_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database/DatabaseQueue.cpp
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database/DatabaseWorker.cpp
  DatabaseQueueTests.cpp
)

target_include_directories(database_queue_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Configuration
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database
  ${CMAKE_SOURCE_DIR}/src/server/shared/DataStores
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Dynamic
  ${CMAKE_SOURCE_DIR}/src/server/shared/Logging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Network
  ${CMAKE_SOURCE_DIR}/src/server/shared/Packets
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
  ${Boost_INCLUDE_DIRS}
  ${MYSQL_INCLUDE_DIR}
)

if(TARGET Boost::headers)
  target_link_libraries(database_queue_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(database_queue_tests Boost::boost)
endif()

target_link_libraries(database_queue_tests Threads::Threads)

add_test(NAME database_queue_tests COMMAND database_queue_tests)

add_executable(database_setup_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database/DatabaseSetup/DatabaseSetup.cpp
  DatabaseSetupTests.cpp
)

target_include_directories(database_setup_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database/DatabaseSetup
)

add_test(NAME database_setup_tests COMMAND database_setup_tests)

add_executable(realm_socket_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Packets/ByteBuffer.cpp
  ${CMAKE_SOURCE_DIR}/src/server/authserver/Server/RealmSocket.cpp
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging/Errors.cpp
  ${CMAKE_SOURCE_DIR}/src/server/shared/Packets/PacketLogServer.cpp
  PacketLogServerConfigStub.cpp
  RealmSocketLogStub.cpp
  RealmSocketTests.cpp
)

target_include_directories(realm_socket_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Configuration
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database
  ${CMAKE_SOURCE_DIR}/src/server/shared/DataStores
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Dynamic
  ${CMAKE_SOURCE_DIR}/src/server/shared/Logging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Network
  ${CMAKE_SOURCE_DIR}/src/server/shared/Packets
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
  ${CMAKE_SOURCE_DIR}/src/server/authserver/Server
  ${Boost_INCLUDE_DIRS}
  ${MYSQL_INCLUDE_DIR}
  ${OPENSSL_INCLUDE_DIR}
)

if(TARGET Boost::headers)
  target_link_libraries(realm_socket_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(realm_socket_tests Boost::boost)
endif()

target_link_libraries(realm_socket_tests
  Threads::Threads
)

add_test(NAME realm_socket_tests COMMAND realm_socket_tests)

add_executable(auth_patch_transfer_tests
  AuthPatchTransferTests.cpp
)

target_include_directories(auth_patch_transfer_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/authserver/Server
)

add_test(NAME auth_patch_transfer_tests COMMAND auth_patch_transfer_tests)

add_executable(login_identity_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Auth/LoginIdentity.cpp
  LoginIdentityTests.cpp
)

target_include_directories(login_identity_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Auth
)

add_test(NAME login_identity_tests COMMAND login_identity_tests)

add_executable(totp_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Auth/TOTP.cpp
  ${CMAKE_SOURCE_DIR}/src/server/shared/Cryptography/CryptoRandom.cpp
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging/Errors.cpp
  TOTPTests.cpp
)

target_include_directories(totp_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Auth
  ${CMAKE_SOURCE_DIR}/src/server/shared/Cryptography
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${OPENSSL_INCLUDE_DIR}
)

target_link_libraries(totp_tests
  ${OPENSSL_LIBRARIES}
)

add_test(NAME totp_tests COMMAND totp_tests)

add_executable(account_data_utils_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities/AccountDataUtils.cpp
  AccountDataUtilsTests.cpp
)

target_include_directories(account_data_utils_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
)

add_test(NAME account_data_utils_tests COMMAND account_data_utils_tests)

add_executable(account_data_update_handler_tests
  AccountDataUpdateHandlerTests.cpp
)

target_compile_definitions(account_data_update_handler_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME account_data_update_handler_tests COMMAND account_data_update_handler_tests)

add_executable(world_auth_identity_tests
  WorldAuthIdentityTests.cpp
)

target_compile_definitions(world_auth_identity_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME world_auth_identity_tests COMMAND world_auth_identity_tests)

add_executable(character_creation_realm_limit_tests
  CharacterCreationRealmLimitTests.cpp
)

target_compile_definitions(character_creation_realm_limit_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME character_creation_realm_limit_tests COMMAND character_creation_realm_limit_tests)

add_executable(account_email_conversion_tests
  AccountEmailConversionTests.cpp
)

target_compile_definitions(account_email_conversion_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME account_email_conversion_tests COMMAND account_email_conversion_tests)

add_executable(network_address_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities/NetworkAddress.cpp
  NetworkAddressTests.cpp
)

target_include_directories(network_address_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(network_address_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(network_address_tests Boost::boost)
endif()

add_test(NAME network_address_tests COMMAND network_address_tests)

add_executable(memory_usage_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities/MemoryUsage.cpp
  MemoryUsageTests.cpp
)

target_include_directories(memory_usage_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
)

add_test(NAME memory_usage_tests COMMAND memory_usage_tests)

add_executable(gm_note_utils_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities/GMNoteUtils.cpp
  GMNoteUtilsTests.cpp
)

target_include_directories(gm_note_utils_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
)

add_test(NAME gm_note_utils_tests COMMAND gm_note_utils_tests)

add_executable(boost_asio_utils_tests
  BoostAsioUtilsTests.cpp
)

target_include_directories(boost_asio_utils_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Network
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(boost_asio_utils_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(boost_asio_utils_tests Boost::boost)
endif()

add_test(NAME boost_asio_utils_tests COMMAND boost_asio_utils_tests)

add_executable(boost_asio_work_tests
  BoostAsioWorkTests.cpp
)

target_include_directories(boost_asio_work_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(boost_asio_work_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(boost_asio_work_tests Boost::boost)
endif()

add_test(NAME boost_asio_work_tests COMMAND boost_asio_work_tests)

add_executable(boost_asio_write_queue_tests
  BoostAsioWriteQueueTests.cpp
)

target_include_directories(boost_asio_write_queue_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Network
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(boost_asio_write_queue_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(boost_asio_write_queue_tests Boost::boost)
endif()

add_test(NAME boost_asio_write_queue_tests COMMAND boost_asio_write_queue_tests)

add_executable(boost_asio_executor_tests
  BoostAsioExecutorTests.cpp
)

target_include_directories(boost_asio_executor_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(boost_asio_executor_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(boost_asio_executor_tests Boost::boost)
endif()

add_test(NAME boost_asio_executor_tests COMMAND boost_asio_executor_tests)

add_executable(boost_asio_thread_group_tests
  BoostAsioThreadGroupTests.cpp
)

target_include_directories(boost_asio_thread_group_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(boost_asio_thread_group_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(boost_asio_thread_group_tests Boost::boost)
endif()

target_link_libraries(boost_asio_thread_group_tests Threads::Threads)

add_test(NAME boost_asio_thread_group_tests COMMAND boost_asio_thread_group_tests)

add_executable(boost_asio_thread_tests
  BoostAsioThreadTests.cpp
)

target_include_directories(boost_asio_thread_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(boost_asio_thread_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(boost_asio_thread_tests Boost::boost)
endif()

target_link_libraries(boost_asio_thread_tests Threads::Threads)

add_test(NAME boost_asio_thread_tests COMMAND boost_asio_thread_tests)

add_executable(boost_asio_task_runner_tests
  BoostAsioTaskRunnerTests.cpp
)

target_include_directories(boost_asio_task_runner_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(boost_asio_task_runner_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(boost_asio_task_runner_tests Boost::boost)
endif()

target_link_libraries(boost_asio_task_runner_tests Threads::Threads)

add_test(NAME boost_asio_task_runner_tests COMMAND boost_asio_task_runner_tests)

add_executable(delay_executor_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading/DelayExecutor.cpp
  DelayExecutorTests.cpp
)

target_include_directories(delay_executor_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(delay_executor_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(delay_executor_tests Boost::boost)
endif()

target_link_libraries(delay_executor_tests Threads::Threads)

add_test(NAME delay_executor_tests COMMAND delay_executor_tests)

add_executable(time_utils_tests
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities/ServerRestartSchedule.cpp
  TimeUtilsTests.cpp
)

target_include_directories(time_utils_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
)

add_test(NAME time_utils_tests COMMAND time_utils_tests)

add_executable(sfmt_random_tests
  SfmtRandomTests.cpp
)

target_include_directories(sfmt_random_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/dep/SFMT
)

target_link_libraries(sfmt_random_tests SFMT)

add_test(NAME sfmt_random_tests COMMAND sfmt_random_tests)

add_executable(sfsoap_service_tests
  SFSoapServiceTests.cpp
)

target_include_directories(sfsoap_service_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${CMAKE_SOURCE_DIR}/src/server/worldserver/SFSoap
  ${Boost_INCLUDE_DIRS}
)

if(TARGET Boost::headers)
  target_link_libraries(sfsoap_service_tests Boost::headers)
elseif(TARGET Boost::boost)
  target_link_libraries(sfsoap_service_tests Boost::boost)
endif()

target_link_libraries(sfsoap_service_tests Threads::Threads)

add_test(NAME sfsoap_service_tests COMMAND sfsoap_service_tests)
set_tests_properties(sfsoap_service_tests PROPERTIES TIMEOUT 15)

add_executable(world_socket_session_state_tests
  WorldSocketSessionStateTests.cpp
)

target_include_directories(world_socket_session_state_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/game/Server
)

add_test(NAME world_socket_session_state_tests COMMAND world_socket_session_state_tests)

add_executable(player_dump_schema_tests
  PlayerDumpSchemaTests.cpp
)

target_include_directories(player_dump_schema_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/game/Tools
)

target_compile_definitions(player_dump_schema_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME player_dump_schema_tests COMMAND player_dump_schema_tests)

add_executable(spell_book_packet_tests
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Player/SpellBookPackets.cpp
  GameDomainTestSupport.cpp
  SpellBookPacketTests.cpp
)

target_include_directories(spell_book_packet_tests PRIVATE
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Logging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Packets
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Player
  ${CMAKE_SOURCE_DIR}/src/server/game/Server
  ${CMAKE_SOURCE_DIR}/src/server/game/Server/Protocol
)

add_test(NAME spell_book_packet_tests COMMAND spell_book_packet_tests)

add_executable(movement_opcode_table_tests
  MovementOpcodeTableTests.cpp
)

target_compile_definitions(movement_opcode_table_tests PRIVATE SKYFIRE_SOURCE_DIR="${CMAKE_SOURCE_DIR}")

add_test(NAME movement_opcode_table_tests COMMAND movement_opcode_table_tests)

add_executable(spell_charge_persistence_tests
  SpellChargePersistenceTests.cpp
)

target_include_directories(spell_charge_persistence_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells
)

add_test(NAME spell_charge_persistence_tests COMMAND spell_charge_persistence_tests)

add_executable(allow_only_ability_cast_tests
  AllowOnlyAbilityCastTests.cpp
)

target_include_directories(allow_only_ability_cast_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells
)

add_test(NAME allow_only_ability_cast_tests COMMAND allow_only_ability_cast_tests)

add_executable(paladin_spell_calculation_tests
  PaladinSpellCalculationTests.cpp
)

target_include_directories(paladin_spell_calculation_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
  ${CMAKE_SOURCE_DIR}/src/server/scripts/Spells
)

add_test(NAME paladin_spell_calculation_tests COMMAND paladin_spell_calculation_tests)

add_executable(pvp_resilience_tests
  PvpResilienceTests.cpp
)

target_include_directories(pvp_resilience_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/game/Combat
)

add_test(NAME pvp_resilience_tests COMMAND pvp_resilience_tests)

add_executable(pvp_toggle_handler_tests
  PvpToggleHandlerTests.cpp
)

target_compile_definitions(pvp_toggle_handler_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME pvp_toggle_handler_tests COMMAND pvp_toggle_handler_tests)

add_executable(pvp_power_tests
  PvpPowerTests.cpp
)

target_include_directories(pvp_power_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/dep/recastnavigation/Detour
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/game/Combat
  ${CMAKE_SOURCE_DIR}/src/server/game/Miscellaneous
)

add_test(NAME pvp_power_tests COMMAND pvp_power_tests)

add_executable(paladin_script_registration_tests
  PaladinScriptRegistrationTests.cpp
)

target_include_directories(paladin_script_registration_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
)

target_compile_definitions(paladin_script_registration_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME paladin_script_registration_tests COMMAND paladin_script_registration_tests)

add_executable(hunter_improved_serpent_sting_tests
  HunterImprovedSerpentStingTests.cpp
)

target_include_directories(hunter_improved_serpent_sting_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
)

target_compile_definitions(hunter_improved_serpent_sting_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME hunter_improved_serpent_sting_tests COMMAND hunter_improved_serpent_sting_tests)

add_executable(talent_cooldown_removal_tests
  TalentCooldownRemovalTests.cpp
)

target_compile_definitions(talent_cooldown_removal_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME talent_cooldown_removal_tests COMMAND talent_cooldown_removal_tests)

add_executable(death_knight_anti_magic_zone_tests
  DeathKnightAntiMagicZoneTests.cpp
)

target_include_directories(death_knight_anti_magic_zone_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
)

target_compile_definitions(death_knight_anti_magic_zone_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME death_knight_anti_magic_zone_tests COMMAND death_knight_anti_magic_zone_tests)

add_executable(death_knight_scent_of_blood_tests
  DeathKnightScentOfBloodTests.cpp
)

target_include_directories(death_knight_scent_of_blood_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
)

target_compile_definitions(death_knight_scent_of_blood_tests PRIVATE SKYFIRE_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\")

add_test(NAME death_knight_scent_of_blood_tests COMMAND death_knight_scent_of_blood_tests)

add_executable(battle_pet_packet_tests
  BattlePetTestStores.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/BattlePet/BattlePet.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/BattlePet/BattlePetPackets.cpp
  GameDomainTestSupport.cpp
  BattlePetPacketTests.cpp
)


add_test(NAME battle_pet_packet_tests COMMAND battle_pet_packet_tests)

add_executable(gossip_schema_tests
  ${CMAKE_SOURCE_DIR}/src/server/game/Globals/GossipSchema.cpp
  GossipSchemaTests.cpp
)

target_include_directories(gossip_schema_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/game/Globals
)

add_test(NAME gossip_schema_tests COMMAND gossip_schema_tests)

add_executable(npc_text_locale_columns_tests
  NpcTextLocaleColumnsTests.cpp
)

target_include_directories(npc_text_locale_columns_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/game/Globals
)

add_test(NAME npc_text_locale_columns_tests COMMAND npc_text_locale_columns_tests)

add_executable(legacy_transport_support_tests
  ${CMAKE_SOURCE_DIR}/src/server/game/Maps/LegacyTransportSupport.cpp
  LegacyTransportSupportTests.cpp
)

target_include_directories(legacy_transport_support_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/game/Maps
)

add_test(NAME legacy_transport_support_tests COMMAND legacy_transport_support_tests)

add_executable(pet_transport_support_tests
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Transport/PetTransportSupport.cpp
  PetTransportSupportTests.cpp
)

target_include_directories(pet_transport_support_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Transport
)

add_test(NAME pet_transport_support_tests COMMAND pet_transport_support_tests)

add_executable(loot_count_tests
  LootCountTests.cpp
)

target_include_directories(loot_count_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/game/Loot
)

add_test(NAME loot_count_tests COMMAND loot_count_tests)

add_executable(kill_reward_rules_tests
  KillRewardRulesTests.cpp
)

target_include_directories(kill_reward_rules_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/game/Loot
)

add_test(NAME kill_reward_rules_tests COMMAND kill_reward_rules_tests)

add_executable(loot_packet_encoding_tests
  LootPacketEncodingTests.cpp
)

target_include_directories(loot_packet_encoding_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Packets
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
  ${CMAKE_SOURCE_DIR}/src/server/game/Loot
)

add_test(NAME loot_packet_encoding_tests COMMAND loot_packet_encoding_tests)

add_executable(loot_object_guid_tests
  LootObjectGuidTests.cpp
)

target_include_directories(loot_object_guid_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Object
)

add_test(NAME loot_object_guid_tests COMMAND loot_object_guid_tests)

add_executable(darkmoon_shooting_gallery_tests
  DarkmoonShootingGalleryTests.cpp
)

target_include_directories(darkmoon_shooting_gallery_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/scripts/Events/darkmoonfaire
)

add_test(NAME darkmoon_shooting_gallery_tests COMMAND darkmoon_shooting_gallery_tests)

add_executable(darkmoon_ring_toss_tests
  DarkmoonRingTossTests.cpp
)

target_include_directories(darkmoon_ring_toss_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/scripts/Events/darkmoonfaire
)

add_test(NAME darkmoon_ring_toss_tests COMMAND darkmoon_ring_toss_tests)

add_executable(darkmoon_tonk_challenge_tests
  DarkmoonTonkChallengeTests.cpp
)

target_include_directories(darkmoon_tonk_challenge_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/scripts/Events/darkmoonfaire
)

add_test(NAME darkmoon_tonk_challenge_tests COMMAND darkmoon_tonk_challenge_tests)

add_executable(darkmoon_cannon_tests
  DarkmoonCannonTests.cpp
)

target_include_directories(darkmoon_cannon_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/scripts/Events/darkmoonfaire
)

add_test(NAME darkmoon_cannon_tests COMMAND darkmoon_cannon_tests)

add_executable(darkmoon_faire_tests
  DarkmoonFaireTests.cpp
)

target_include_directories(darkmoon_faire_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/scripts/Events/darkmoonfaire
)

add_test(NAME darkmoon_faire_tests COMMAND darkmoon_faire_tests)

add_executable(game_event_schedule_tests
  ${CMAKE_SOURCE_DIR}/src/server/game/Events/GameEventSchedule.cpp
  GameEventScheduleTests.cpp
)

target_include_directories(game_event_schedule_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/game/Events
)

add_test(NAME game_event_schedule_tests COMMAND game_event_schedule_tests)

add_executable(game_domain_tests
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Player/PlayerRestState.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/Auras/SpellAuraMetadata.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/SpellCalculations.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/SpellCombatMetadata.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/SpellEffectMetadata.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/SpellItemMetadata.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/SpellMovementMetadata.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/SpellSummonMetadata.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/SpellTargeting.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Diagnostics/RuntimeMetrics.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Maps/MapLifecycle.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Maps/LegacyTransportSupport.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Globals/ObjectAccessorLifecycle.cpp
  ${CMAKE_SOURCE_DIR}/src/server/worldserver/WorldThread/WorldShutdownLifecycle.cpp
  GameDomainTestSupport.cpp
  GameDomainTests.cpp
)

set(SKYFIRE_GAME_TEST_INCLUDE_DIRS
  ${CMAKE_BINARY_DIR}
  ${CMAKE_SOURCE_DIR}/dep/g3dlite/include
  ${CMAKE_SOURCE_DIR}/dep/recastnavigation/Detour
  ${CMAKE_SOURCE_DIR}/dep/recastnavigation/Recast
  ${CMAKE_SOURCE_DIR}/src/server/collision
  ${CMAKE_SOURCE_DIR}/src/server/collision/Management
  ${CMAKE_SOURCE_DIR}/src/server/collision/Models
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/shared/Configuration
  ${CMAKE_SOURCE_DIR}/src/server/shared/Cryptography
  ${CMAKE_SOURCE_DIR}/src/server/shared/Database
  ${CMAKE_SOURCE_DIR}/src/server/shared/DataStores
  ${CMAKE_SOURCE_DIR}/src/server/shared/Debugging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Dynamic
  ${CMAKE_SOURCE_DIR}/src/server/shared/Dynamic/LinkedReference
  ${CMAKE_SOURCE_DIR}/src/server/shared/Logging
  ${CMAKE_SOURCE_DIR}/src/server/shared/Packets
  ${CMAKE_SOURCE_DIR}/src/server/shared/Platform
  ${CMAKE_SOURCE_DIR}/src/server/shared/Threading
  ${CMAKE_SOURCE_DIR}/src/server/shared/Utilities
  ${CMAKE_SOURCE_DIR}/src/server/game
  ${CMAKE_SOURCE_DIR}/src/server/game/Accounts
  ${CMAKE_SOURCE_DIR}/src/server/game/Addons
  ${CMAKE_SOURCE_DIR}/src/server/game/Achievements
  ${CMAKE_SOURCE_DIR}/src/server/game/AI
  ${CMAKE_SOURCE_DIR}/src/server/game/AI/CoreAI
  ${CMAKE_SOURCE_DIR}/src/server/game/AI/ScriptedAI
  ${CMAKE_SOURCE_DIR}/src/server/game/AI/SmartScripts
  ${CMAKE_SOURCE_DIR}/src/server/game/BattlePet
  ${CMAKE_SOURCE_DIR}/src/server/game/Chat
  ${CMAKE_SOURCE_DIR}/src/server/game/Combat
  ${CMAKE_SOURCE_DIR}/src/server/game/Conditions
  ${CMAKE_SOURCE_DIR}/src/server/game/DataStores
  ${CMAKE_SOURCE_DIR}/src/server/game/Diagnostics
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Creature
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/GameObject
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Item
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Item/Container
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Object
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Object/Updates
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Pet
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Player
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Transport
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Unit
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Vehicle
  ${CMAKE_SOURCE_DIR}/src/server/game/Globals
  ${CMAKE_SOURCE_DIR}/src/server/game/Grids
  ${CMAKE_SOURCE_DIR}/src/server/game/Grids/Cells
  ${CMAKE_SOURCE_DIR}/src/server/game/Grids/Notifiers
  ${CMAKE_SOURCE_DIR}/src/server/game/Groups
  ${CMAKE_SOURCE_DIR}/src/server/game/Guilds
  ${CMAKE_SOURCE_DIR}/src/server/game/Handlers
  ${CMAKE_SOURCE_DIR}/src/server/game/Instances
  ${CMAKE_SOURCE_DIR}/src/server/game/Loot
  ${CMAKE_SOURCE_DIR}/src/server/game/Maps
  ${CMAKE_SOURCE_DIR}/src/server/game/Miscellaneous
  ${CMAKE_SOURCE_DIR}/src/server/game/Movement
  ${CMAKE_SOURCE_DIR}/src/server/game/Movement/MovementGenerators
  ${CMAKE_SOURCE_DIR}/src/server/game/Movement/Spline
  ${CMAKE_SOURCE_DIR}/src/server/game/Movement/Waypoints
  ${CMAKE_SOURCE_DIR}/src/server/game/Opcodes
  ${CMAKE_SOURCE_DIR}/src/server/game/Quests
  ${CMAKE_SOURCE_DIR}/src/server/game/Scripting
  ${CMAKE_SOURCE_DIR}/src/server/game/Server
  ${CMAKE_SOURCE_DIR}/src/server/game/Server/Protocol
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells
  ${CMAKE_SOURCE_DIR}/src/server/game/Spells/Auras
  ${CMAKE_SOURCE_DIR}/src/server/game/Tools
  ${CMAKE_SOURCE_DIR}/src/server/game/World
  ${CMAKE_SOURCE_DIR}/src/server/worldserver/WorldThread
  ${Boost_INCLUDE_DIRS}
  ${MYSQL_INCLUDE_DIR}
)

target_include_directories(game_domain_tests PRIVATE ${SKYFIRE_GAME_TEST_INCLUDE_DIRS})
target_include_directories(battle_pet_packet_tests PRIVATE ${SKYFIRE_GAME_TEST_INCLUDE_DIRS})

add_test(NAME game_domain_tests COMMAND game_domain_tests)

add_executable(profession_skill_field_tests ProfessionSkillFieldTests.cpp)
target_include_directories(profession_skill_field_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Object/Updates
)
add_test(NAME profession_skill_field_tests COMMAND profession_skill_field_tests)

add_executable(object_entry_condition_tests ObjectEntryConditionTests.cpp)
target_include_directories(object_entry_condition_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/game/Conditions
)
add_test(NAME object_entry_condition_tests COMMAND object_entry_condition_tests)

add_executable(krazz_cannon_trajectory_tests KrazzCannonTrajectoryTests.cpp)
target_include_directories(krazz_cannon_trajectory_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/scripts/EasternKingdoms/TwilightHighlands
)
add_test(NAME krazz_cannon_trajectory_tests COMMAND krazz_cannon_trajectory_tests)

add_executable(vanessa_encounter_rules_tests VanessaEncounterRulesTests.cpp)
target_include_directories(vanessa_encounter_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/EasternKingdoms/Deadmines)
add_test(NAME vanessa_encounter_rules_tests COMMAND vanessa_encounter_rules_tests)

add_executable(deadmines_teleporter_rules_tests DeadminesTeleporterRulesTests.cpp)
target_include_directories(deadmines_teleporter_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/EasternKingdoms/Deadmines)
add_test(NAME deadmines_teleporter_rules_tests COMMAND deadmines_teleporter_rules_tests)

if(TARGET worldserver)
  add_executable(auction_mail_delivery_tests AuctionMailDeliveryTests.cpp)
  target_include_directories(auction_mail_delivery_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES>)
  target_link_libraries(auction_mail_delivery_tests ${PVP_TEST_LIBRARIES})
  add_test(NAME auction_mail_delivery_tests COMMAND auction_mail_delivery_tests)
  set_tests_properties(auction_mail_delivery_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  if(MSVC)
    skyfire_copy_windows_runtime_dependencies(auction_mail_delivery_tests)
  endif()
  add_executable(hook_adapter_tests HookAdapterTests.cpp)
  target_include_directories(hook_adapter_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES>)
  target_link_libraries(hook_adapter_tests ${PVP_TEST_LIBRARIES})
  add_test(NAME hook_adapter_tests COMMAND hook_adapter_tests)
  set_tests_properties(hook_adapter_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  if(MSVC)
    skyfire_copy_windows_runtime_dependencies(hook_adapter_tests)
  endif()
  add_executable(auction_replication_tests AuctionReplicationTests.cpp)
  target_include_directories(auction_replication_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES>)
  target_link_libraries(auction_replication_tests ${PVP_TEST_LIBRARIES})
  add_test(NAME auction_replication_tests COMMAND auction_replication_tests)
  set_tests_properties(auction_replication_tests PROPERTIES WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
  if(MSVC)
    skyfire_copy_windows_runtime_dependencies(auction_replication_tests)
  endif()
endif()

# Module permission storage is independent of auth SQL and the game runtime.
add_executable(module_permission_tests
  ModulePermissionTests.cpp
  ${CMAKE_SOURCE_DIR}/src/server/game/Accounts/ModulePermissions.cpp
)
target_include_directories(module_permission_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Accounts)
add_test(NAME module_permission_tests COMMAND module_permission_tests)

if(TARGET worldserver)
  add_executable(module_rbac_integration_tests ModuleRBACIntegrationTests.cpp)
  target_include_directories(module_rbac_integration_tests PRIVATE $<TARGET_PROPERTY:game,INCLUDE_DIRECTORIES>)
  get_target_property(MODULE_RBAC_TEST_LIBRARIES worldserver LINK_LIBRARIES)
  target_link_libraries(module_rbac_integration_tests ${MODULE_RBAC_TEST_LIBRARIES})
  add_test(NAME module_rbac_integration_tests COMMAND module_rbac_integration_tests)
  set_tests_properties(module_rbac_integration_tests PROPERTIES SKIP_RETURN_CODE 77)
endif()

add_executable(redridge_finale_rules_tests RedridgeFinaleRulesTests.cpp)
target_include_directories(redridge_finale_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/EasternKingdoms)
add_test(NAME redridge_finale_rules_tests COMMAND redridge_finale_rules_tests)

add_executable(druid_stampede_removal_tests DruidStampedeRemovalTests.cpp)
target_include_directories(druid_stampede_removal_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Spells)
add_test(NAME druid_stampede_removal_tests COMMAND druid_stampede_removal_tests)

add_executable(bot_client_update_policy_tests BotClientUpdatePolicyTests.cpp)
target_include_directories(bot_client_update_policy_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Server/Protocol)
add_test(NAME bot_client_update_policy_tests COMMAND bot_client_update_policy_tests)

add_executable(legacy_transport_start_state_tests LegacyTransportStartStateTests.cpp)
target_include_directories(legacy_transport_start_state_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Entities/GameObject)
add_test(NAME legacy_transport_start_state_tests COMMAND legacy_transport_start_state_tests)

add_executable(vendor_requirements_tests VendorRequirementsTests.cpp)
target_include_directories(vendor_requirements_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Player)
add_test(NAME vendor_requirements_tests COMMAND vendor_requirements_tests)

add_executable(stranglethorn_fishing_tests
  ${CMAKE_SOURCE_DIR}/src/server/game/Events/StranglethornFishingPolicy.cpp
  StranglethornFishingTests.cpp
)
target_include_directories(stranglethorn_fishing_tests PRIVATE
  ${CMAKE_SOURCE_DIR}/src/server/shared
  ${CMAKE_SOURCE_DIR}/src/server/game/Events
)
add_test(NAME stranglethorn_fishing_tests COMMAND stranglethorn_fishing_tests)

add_executable(booty_bay_quest_policy_tests BootyBayQuestPolicyTests.cpp)
target_include_directories(booty_bay_quest_policy_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/EasternKingdoms)
add_test(NAME booty_bay_quest_policy_tests COMMAND booty_bay_quest_policy_tests)

add_executable(gurubashi_arena_policy_tests GurubashiArenaPolicyTests.cpp)
target_include_directories(gurubashi_arena_policy_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/EasternKingdoms)
add_test(NAME gurubashi_arena_policy_tests COMMAND gurubashi_arena_policy_tests)

add_executable(daily_quest_status_tests DailyQuestStatusTests.cpp)
target_include_directories(daily_quest_status_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Entities/Player)
add_test(NAME daily_quest_status_tests COMMAND daily_quest_status_tests)

add_executable(kezan_opening_rules_tests KezanOpeningRulesTests.cpp)
target_include_directories(kezan_opening_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Maelstrom)
add_test(NAME kezan_opening_rules_tests COMMAND kezan_opening_rules_tests)

add_executable(quest_marker_phase_tests QuestMarkerPhaseTests.cpp)
target_include_directories(quest_marker_phase_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Quests)
add_test(NAME quest_marker_phase_tests COMMAND quest_marker_phase_tests)

add_executable(wandering_isle_combat_rules_tests WanderingIsleCombatRulesTests.cpp)
target_include_directories(wandering_isle_combat_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME wandering_isle_combat_rules_tests COMMAND wandering_isle_combat_rules_tests)

add_executable(challenger_fire_visibility_tests ChallengerFireVisibilityTests.cpp)
target_include_directories(challenger_fire_visibility_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME challenger_fire_visibility_tests COMMAND challenger_fire_visibility_tests)

add_executable(tushui_meditation_tests TushuiMeditationTests.cpp)
target_include_directories(tushui_meditation_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME tushui_meditation_tests COMMAND tushui_meditation_tests)

add_executable(random_movement_eligibility_tests RandomMovementEligibilityTests.cpp)
target_include_directories(random_movement_eligibility_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Movement/MovementGenerators)
add_test(NAME random_movement_eligibility_tests COMMAND random_movement_eligibility_tests)

add_executable(huo_temple_arrival_tests HuoTempleArrivalTests.cpp)
target_include_directories(huo_temple_arrival_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME huo_temple_arrival_tests COMMAND huo_temple_arrival_tests)

add_executable(huo_temple_scene_tests HuoTempleSceneTests.cpp)
target_include_directories(huo_temple_scene_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME huo_temple_scene_tests COMMAND huo_temple_scene_tests)

add_executable(temple_story_phases_tests TempleStoryPhasesTests.cpp)
target_include_directories(temple_story_phases_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle ${CMAKE_SOURCE_DIR}/src/server/game/Quests)
add_test(NAME temple_story_phases_tests COMMAND temple_story_phases_tests)

add_executable(singing_pool_curses_tests SingingPoolCursesTests.cpp)
target_include_directories(singing_pool_curses_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME singing_pool_curses_tests COMMAND singing_pool_curses_tests)

add_executable(jojo_reed_scene_tests JojoReedSceneTests.cpp)
target_include_directories(jojo_reed_scene_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME jojo_reed_scene_tests COMMAND jojo_reed_scene_tests)

add_executable(water_wander_bounds_tests WaterWanderBoundsTests.cpp)
target_include_directories(water_wander_bounds_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/game/Movement/MovementGenerators)
add_test(NAME water_wander_bounds_tests COMMAND water_wander_bounds_tests)

add_executable(shu_rock_jump_route_tests ShuRockJumpRouteTests.cpp)
target_include_directories(shu_rock_jump_route_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Spells)
add_test(NAME shu_rock_jump_route_tests COMMAND shu_rock_jump_route_tests)

add_executable(singing_pool_story_tests SingingPoolStoryTests.cpp)
target_include_directories(singing_pool_story_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME singing_pool_story_tests COMMAND singing_pool_story_tests)

add_executable(shu_water_game_tests ShuWaterGameTests.cpp)
target_include_directories(shu_water_game_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME shu_water_game_tests COMMAND shu_water_game_tests)

add_executable(singing_pools_cart_tests SingingPoolsCartTests.cpp)
target_include_directories(singing_pools_cart_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME singing_pools_cart_tests COMMAND singing_pools_cart_tests)

add_executable(wugou_wake_scene_tests WugouWakeSceneTests.cpp)
target_include_directories(wugou_wake_scene_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME wugou_wake_scene_tests COMMAND wugou_wake_scene_tests)

add_executable(fe_feng_quest_rules_tests FeFengQuestRulesTests.cpp)
target_include_directories(fe_feng_quest_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME fe_feng_quest_rules_tests COMMAND fe_feng_quest_rules_tests)

add_executable(dafeng_wind_rules_tests DafengWindRulesTests.cpp)
target_include_directories(dafeng_wind_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME dafeng_wind_rules_tests COMMAND dafeng_wind_rules_tests)

add_executable(skies_combat_rules_tests SkiesCombatRulesTests.cpp)
target_include_directories(skies_combat_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME skies_combat_rules_tests COMMAND skies_combat_rules_tests)

add_executable(balloon_scene_rules_tests BalloonSceneRulesTests.cpp)
target_include_directories(balloon_scene_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME balloon_scene_rules_tests COMMAND balloon_scene_rules_tests)

add_executable(bidden_gate_rules_tests BiddenGateRulesTests.cpp)
target_include_directories(bidden_gate_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME bidden_gate_rules_tests COMMAND bidden_gate_rules_tests)

add_executable(pei_wu_event_rules_tests PeiWuEventRulesTests.cpp)
target_include_directories(pei_wu_event_rules_tests PRIVATE ${CMAKE_SOURCE_DIR}/src/server/scripts/Pandaria/WanderingIsle)
add_test(NAME pei_wu_event_rules_tests COMMAND pei_wu_event_rules_tests)
