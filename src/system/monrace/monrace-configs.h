/*!
 * @file monrace-configs.h
 * @brief プレイヤーが変えたモンスター種族の表示シンボル一覧
 */

#pragma once

#include "system/enums/monrace/monrace-id.h"
#include "system/monrace/monrace-config.h"
#include "util/abstract-vector-wrapper.h"

class DisplaySymbol;
class MonraceConfigs : public util::AbstractVectorWrapper<MonraceConfig> {
public:
    MonraceConfigs(const MonraceConfigs &) = delete;
    MonraceConfigs &operator=(const MonraceConfigs &) = delete;
    MonraceConfigs(MonraceConfigs &&) = delete;
    MonraceConfigs &operator=(MonraceConfigs &&) = delete;
    ~MonraceConfigs() override;

    static MonraceConfigs &get_instance();
    void initialize();
    void ensure(MonraceId monrace_id);
    const MonraceConfig &get_config(MonraceId monrace_id) const;
    MonraceConfig &get_config(MonraceId monrace_id);
    const DisplaySymbol &get_symbol(MonraceId monrace_id) const;
    DisplaySymbol &get_symbol(MonraceId monrace_id);
    void reset_from_definitions();

private:
    MonraceConfigs() = default;

    static MonraceConfigs instance;
    std::vector<MonraceConfig> configs;

    void validate(MonraceId monrace_id) const;

    std::vector<MonraceConfig> &get_inner_container() override
    {
        return this->configs;
    }
};
