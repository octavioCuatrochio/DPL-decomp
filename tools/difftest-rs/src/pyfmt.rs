//! Python float formatting / rounding the tester depends on: repr(x), round(x, n), f"{x:g}".

/// Shortest round-trip digits of |x| (no leading/trailing zeros) and decpt: |x| = 0.DIGITS * 10^decpt.
fn shortest(x: f64) -> (String, i32) {
    // Rust's shortest form gives the digit count; when two strings of that length round-trip, Python
    // (dtoa mode 0) takes the one nearest the exact value: the correctly rounded one of that length.
    let s = format!("{:e}", x.abs()); // e.g. "1.2345e-5"
    let n = s.split_once('e').unwrap().0.chars().filter(|c| c.is_ascii_digit()).count();
    let s = format!("{:.*e}", n - 1, x.abs());
    let (m, e) = s.split_once('e').unwrap();
    let digits: String = m.chars().filter(|c| *c != '.').collect();
    let digits = digits.trim_end_matches('0').to_string();
    let digits = if digits.is_empty() { "0".to_string() } else { digits };
    (digits, e.parse::<i32>().unwrap() + 1)
}

fn exp_str(e: i32) -> String {
    if e < 0 {
        format!("e-{:02}", -e)
    } else {
        format!("e+{:02}", e)
    }
}

/// repr(float)
pub fn repr(x: f64) -> String {
    if x.is_nan() {
        return "nan".into();
    }
    if x.is_infinite() {
        return if x > 0.0 { "inf".into() } else { "-inf".into() };
    }
    let sign = if x.is_sign_negative() { "-" } else { "" };
    if x == 0.0 {
        return format!("{sign}0.0");
    }
    let (d, decpt) = shortest(x);
    let n = d.len() as i32;
    if decpt <= -4 || decpt > 16 {
        let mant = if n == 1 { d.clone() } else { format!("{}.{}", &d[..1], &d[1..]) };
        return format!("{sign}{mant}{}", exp_str(decpt - 1));
    }
    let body = if decpt <= 0 {
        format!("0.{}{}", "0".repeat((-decpt) as usize), d)
    } else if decpt >= n {
        format!("{}{}.0", d, "0".repeat((decpt - n) as usize))
    } else {
        format!("{}.{}", &d[..decpt as usize], &d[decpt as usize..])
    };
    format!("{sign}{body}")
}

/// round(x, ndigits) for ndigits >= 0 (correctly rounded decimal, ties to even, parsed back).
pub fn round(x: f64, nd: usize) -> f64 {
    if !x.is_finite() || x == 0.0 {
        return x;
    }
    let s = format!("{:.*}", nd, x);
    let v: f64 = s.parse().unwrap();
    if v == 0.0 {
        return if x.is_sign_negative() { -0.0 } else { 0.0 };
    }
    v
}

/// f"{x:g}" (6 significant digits, trailing zeros removed).
pub fn g(x: f64) -> String {
    if x.is_nan() {
        return "nan".into();
    }
    if x.is_infinite() {
        return if x > 0.0 { "inf".into() } else { "-inf".into() };
    }
    let sign = if x.is_sign_negative() { "-" } else { "" };
    if x == 0.0 {
        return format!("{sign}0");
    }
    let s = format!("{:.5e}", x.abs()); // d.ddddde±X, correctly rounded to 6 digits
    let (m, e) = s.split_once('e').unwrap();
    let e: i32 = e.parse().unwrap();
    let digits: String = m.chars().filter(|c| *c != '.').collect();
    if e < -4 || e >= 6 {
        let t = format!("{}.{}", &digits[..1], &digits[1..]);
        let t = t.trim_end_matches('0').trim_end_matches('.');
        return format!("{sign}{t}{}", exp_str(e));
    }
    let decpt = e + 1;
    let body = if decpt <= 0 {
        format!("0.{}{}", "0".repeat((-decpt) as usize), digits)
    } else {
        format!("{}.{}", &digits[..decpt as usize], &digits[decpt as usize..])
    };
    let body = if body.contains('.') {
        body.trim_end_matches('0').trim_end_matches('.').to_string()
    } else {
        body
    };
    format!("{sign}{body}")
}
