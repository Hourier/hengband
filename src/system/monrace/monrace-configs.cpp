/*!
 * @file monrace-configs.cpp
 * @brief プレイヤーが変えたモンスター種族の表示シンボル一覧
 */

#include "system/monrace/monrace-configs.h"
#include "system/angband-exceptions.h"
#include "system/monrace/monrace-definition.h"
#include "system/monrace/monrace-list.h"
#include "util/enum-converter.h"
#include "view/display-symbol.h"
#include <fmt/format.h>

MonraceConfigs MonraceConfigs::instance{};

MonraceConfigs::~MonraceConfigs() = default;

/*!
 * @brief 唯一の一覧を返す
 */
MonraceConfigs &MonraceConfigs::get_instance()
{
    return instance;
}

/*!
 * @brief 定義のシンボルで一覧を作り直す
 */
void MonraceConfigs::initialize()
{
    this->reset_from_definitions();
}

/*!
 * @brief 種族IDの設定枠が無ければ、空のシンボルで足す
 * @param monrace_id モンスター種族ID
 */
void MonraceConfigs::ensure(MonraceId monrace_id)
{
    const auto index = static_cast<size_t>(enum2i(monrace_id));
    while (this->configs.size() <= index) {
        this->configs.emplace_back(DisplaySymbol{});
    }
}

/*!
 * @brief 種族IDの表示設定を返す
 * @param monrace_id モンスター種族ID
 */
const MonraceConfig &MonraceConfigs::get_config(MonraceId monrace_id) const
{
    this->validate(monrace_id);
    return this->configs.at(static_cast<size_t>(enum2i(monrace_id)));
}

/*!
 * @brief 種族IDの表示設定を返す
 * @param monrace_id モンスター種族ID
 * @details テストが定義のあとに種族を足すので、枠が無ければ空のシンボルで足す。
 */
MonraceConfig &MonraceConfigs::get_config(MonraceId monrace_id)
{
    this->ensure(monrace_id);
    return this->configs[static_cast<size_t>(enum2i(monrace_id))];
}

/*!
 * @brief 種族IDの表示シンボルを返す
 * @param monrace_id モンスター種族ID
 */
const DisplaySymbol &MonraceConfigs::get_symbol(MonraceId monrace_id) const
{
    return this->get_config(monrace_id).get_symbol();
}

/*!
 * @brief 種族IDの表示シンボルを返す
 * @param monrace_id モンスター種族ID
 * @details テストが定義のあとに種族を足すので、枠が無ければ空のシンボルで足す。
 */
DisplaySymbol &MonraceConfigs::get_symbol(MonraceId monrace_id)
{
    return this->get_config(monrace_id).get_symbol();
}

/*!
 * @brief 表示設定を定義のシンボルへ戻す
 */
void MonraceConfigs::reset_from_definitions()
{
    const auto &monraces = MonraceList::get_instance();
    this->configs.clear();
    for (const auto &[monrace_id, monrace] : monraces) {
        this->ensure(monrace_id);
        this->configs[static_cast<size_t>(enum2i(monrace_id))].set_symbol(monrace->symbol_definition);
    }
}

void MonraceConfigs::validate(MonraceId monrace_id) const
{
    const auto index = static_cast<size_t>(enum2i(monrace_id));
    if (index >= this->configs.size()) {
        THROW_EXCEPTION(std::runtime_error, fmt::format("Invalid monster race ID: {}", enum2i(monrace_id)));
    }
}
