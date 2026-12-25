#include "DataManager.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace replay {
// why 2 spaces?, tils and get json 🍤
namespace {

matjson::Value attemptToJson(const Attempt& attempt) {
    auto json = matjson::Value::object();
    json["id"] = attempt.id;
    json["startedAt"] = attempt.startedAt;
    json["endedAt"] = attempt.endedAt;
    json["progress"] = attempt.progress;
    json["duration"] = attempt.duration;
    json["completed"] = attempt.completed;
    json["endReason"] = static_cast<int>(attempt.endReason);
    return json;
}

matjson::Value sessionToJson(const Session& session) {
    auto json = matjson::Value::object();
    json["id"] = session.id;
    json["levelID"] = session.levelID;
    json["levelName"] = session.levelName;
    json["practiceMode"] = session.practiceMode;
    json["startedAt"] = session.startedAt;
    json["endedAt"] = session.endedAt;
    auto attempts = matjson::Value::array();
    for (const auto& attempt : session.attempts) {
        attempts.push(attemptToJson(attempt));
    }
    json["attempts"] = attempts;
    return json;
}

Attempt attemptFromJson(const matjson::Value& json) {
    Attempt attempt;
    attempt.id = json["id"].asUInt().unwrapOr(0);
    attempt.startedAt =
        json["startedAt"].asUInt().unwrapOr(0);
    attempt.endedAt =
        json["endedAt"].asUInt().unwrapOr(0);
    attempt.progress =
        json["progress"].asFloat().unwrapOr(0.f);
    attempt.duration =
        json["duration"].asFloat().unwrapOr(0.f);
    attempt.completed =
        json["completed"].asBool().unwrapOr(false);
    int reason =
        json["endReason"].asInt().unwrapOr(3);
    if (reason < 0 || reason > 3)
        reason = 3;
    attempt.endReason =
        static_cast<AttemptEnd>(reason);
    return attempt;
}

Session sessionFromJson(const matjson::Value& json) {
    Session session;
    session.id = json["id"].asUInt().unwrapOr(0);
    session.levelID =
        static_cast<int>(
            json["levelID"].asInt().unwrapOr(0)
        );
    session.levelName =
        json["levelName"].asString().unwrapOr("");
    session.practiceMode =
        json["practiceMode"].asBool().unwrapOr(false);
    session.startedAt =
        json["startedAt"].asUInt().unwrapOr(0);
    session.endedAt =
        json["endedAt"].asUInt().unwrapOr(0);
    auto parsedAttempts = json["attempts"].asArray();

    if (parsedAttempts) {
        for (const auto& item : parsedAttempts.unwrap()) {
            session.attempts.push_back(
                attemptFromJson(item)
            );
        }
    }
    return session;
   }

  }

std::vector<Session> DataManager::load() {
    std::vector<Session> sessions;

    auto root = Mod::get()->getSavedValue<matjson::Value>(
        "database",
        matjson::Value::object()
    );

    if (!root.isObject())
        return sessions;

    auto parsedSessions = root["sessions"].asArray();

    if (!parsedSessions)
        return sessions;

    for (const auto& item : parsedSessions.unwrap()) {
        sessions.push_back(sessionFromJson(item));
    }
    return sessions;
  }

void DataManager::save(
    const std::vector<Session>& sessions
) {
    auto root = matjson::Value::object();
    auto array = matjson::Value::array();

    root["schemaVersion"] = 1;

    for (const auto& session : sessions) {
        array.push(sessionToJson(session));
    }

    root["sessions"] = array;
    Mod::get()->setSavedValue("database", root);
 }
}
