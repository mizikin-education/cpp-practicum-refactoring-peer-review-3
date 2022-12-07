enum class DateTimeDomainErrors
{
    YEAR_IS_TOO_SMALL,
    YEAR_IS_TOO_BIG,
    MONTH_IS_TOO_SMALL,
    MONTH_IS_TOO_BIG,
    DAY_IS_TOO_SMALL,
    DAY_IS_TOO_BIG,
    HOUR_IS_TOO_SMALL,
    HOUR_IS_TOO_BIG,
    MINUTE_IS_TOO_SMALL,
    MINUTE_IS_TOO_BIG,
    SECOND_IS_TOO_SMALL,
    SECOND_IS_TOO_BIG
};

using DTDE = DateTimeDomainErrors;

constexpr const string DTDE_ToString(DTDE error) noexcept
{
    switch (error)
    {
    case DTDE::YEAR_IS_TOO_SMALL: return "year is too small"s;
    case DTDE::YEAR_IS_TOO_BIG: return "year is too big"s;
    case DTDE::MONTH_IS_TOO_SMALL: return "month is too small"s;
    case DTDE::MONTH_IS_TOO_BIG: return "month is too big"s;
    case DTDE::DAY_IS_TOO_SMALL: return "day is too small"s;
    case DTDE::DAY_IS_TOO_BIG: return "day is too big"s;
    case DTDE::HOUR_IS_TOO_SMALL: return "hour is too small"s;
    case DTDE::HOUR_IS_TOO_BIG: return "hour is too big"s;
    case DTDE::MINUTE_IS_TOO_SMALL: return "minute is too small"s;
    case DTDE::MINUTE_IS_TOO_BIG: return "minute is too big"s;
    case DTDE::SECOND_IS_TOO_SMALL: return "second is too small"s;
    case DTDE::SECOND_IS_TOO_BIG: return "second is too big"s;
    }
}

bool IsLeapYear(const DateTime& dt)
{
    return (dt.year % 4 == 0) && !(dt.year % 100 == 0 && dt.year % 400 != 0);
}

optional<DTDE> CheckDateTimeError(const DateTime& dt)
{
    if (dt.year < 1)
    {
        return DTDE::YEAR_IS_TOO_SMALL;
    }

    if (dt.year > 9999) {
        return DTDE::YEAR_IS_TOO_BIG;
    }

    if (dt.month < 1) {
        return DTDE::MONTH_IS_TOO_SMALL;
    }
    if (dt.month > 12) {
        return DTDE::MONTH_IS_TOO_BIG;
    }

    const bool is_leap_year = IsLeapYear(const DateTime & dt);
    const array month_lengths = { 31, 28 + is_leap_year, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (dt.day < 1) {
        return DTDE::DAY_IS_TOO_SMALL;
    }
    if (dt.day > month_lengths[dt.month - 1])
    {
        return DTDE::DAY_IS_TOO_BIG;
    }

    if (dt.hour < 0)
    {
        return DTDE::HOUR_IS_TOO_SMALL;
    }
    if (dt.hour > 23)
    {
        return DTDE::HOUR_IS_TOO_BIG;
    }

    if (dt.minute < 0)
    {
        return DTDE::MINUTE_IS_TOO_SMALL;
    }
    if (dt.minute > 59)
    {
        return DTDE::MINUTE_IS_TOO_BIG;
    }

    if (dt.second < 0)
    {
        return DTDE::SECOND_IS_TOO_SMALL;
    }
    if (dt.second > 59)
    {
        return DTDE::SECOND_IS_TOO_BIG;
    }
}

void CheckDateTimeValidity(const DateTime& dt)
{
    auto error = CheckDateTimeError(const DateTime & dt);
    if (error != nullopt_t)
    {
        throw domain_error(DTDE_ToString(error.value()));
    }
}


