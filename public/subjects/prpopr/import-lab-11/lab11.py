import math
import cmath
import sympy as sp

eps = 1e-10


def cube(x):
    return math.copysign(abs(x) ** (1 / 3), x)


def cardano(a, b, c, d):
    if d == 0:
        return sorted(set([0.0] + quadratic_real(b/a, c/a)))
    p = (3*a*c - b*b) / (3*a*a)
    q = (2*b**3 - 9*a*b*c + 27*a*a*d) / (27*a**3)
    D = (q/2)**2 + (p/3)**3
    tolerance = 1e-14 * max(abs((q/2)**2), abs((p/3)**3))
    if D > tolerance:
        u = cube(-q/2 - math.copysign(math.sqrt(D), q))
        v = -p/(3*u)
        ys = [-q/(u*u-u*v+v*v)]
    elif D < -tolerance:
        angle = math.acos(max(-1, min(1, -q/(2*math.sqrt(-(p/3)**3)))))
        ys = [2*math.sqrt(-p/3)*math.cos((angle+2*math.pi*k)/3) for k in range(3)]
    elif p == 0 and q == 0:
        ys = [0]
    else:
        u = cube(-q/2)
        ys = [2*u, -u]
    return sorted(y-b/(3*a) for y in ys)


def cardano_complex(a, b, c, d):
    if d == 0:
        return [0j] + quadratic_complex(b/a, c/a)
    p = (3*a*c - b*b)/(3*a*a)
    q = (2*b**3 - 9*a*b*c + 27*a*a*d)/(27*a**3)
    D = (q/2)**2 + (p/3)**3
    A = -q/2 + cmath.sqrt(D)
    B = -q/2 - cmath.sqrt(D)
    if abs(B) > abs(A):
        A = B
    if A == 0:
        return [-b/(3*a)]*3
    u0 = A**(1/3)
    roots = []
    for k in range(3):
        u = u0*cmath.exp(2j*math.pi*k/3)
        v = -p/(3*u)
        denominator = u*u-u*v+v*v
        y = u+v
        if abs(y) < max(abs(u), abs(v))/2 and denominator != 0:
            y = -q/denominator
        roots.append(y-b/(3*a))
    return roots


def reduced(a, b, c, d, e):
    b, c, d, e = b/a, c/a, d/a, e/a
    p = c-3*b*b/8
    q = d-b*c/2+b**3/8
    r = e-b*d/4+b*b*c/16-3*b**4/256
    return p, q, r, b/4


def quadratic_real(b, c):
    D = b*b-4*c
    tolerance = 1e-14*max(abs(b*b), abs(4*c))
    if D < -tolerance:
        return []
    if abs(D) <= tolerance:
        return [-b/2]
    root = (-b-math.copysign(math.sqrt(D), b))/2
    return [root, c/root]


def ferrari(a, b, c, d, e):
    if e == 0:
        return sorted(set([0.0] + cardano(a, b, c, d)))
    p, q, r, shift = reduced(a, b, c, d, e)
    ys = []
    if q == 0:
        for z in quadratic_real(p, r):
            if z >= 0:
                ys.extend([math.sqrt(z), -math.sqrt(z)])
    else:
        t = max(cardano(1, -p, -4*r, 4*p*r-q*q))
        z = t-p
        if abs(z) < 1e-7*max(abs(t), abs(p)):
            denominator = z*z+2*p*z+p*p-4*r
            if denominator > 0:
                z = q*q/denominator
        s = math.sqrt(z)
        c1, c2 = t/2-q/(2*s), t/2+q/(2*s)
        if abs(c1) > abs(c2):
            c2 = r/c1
        elif c2 != 0:
            c1 = r/c2
        ys = quadratic_real(s, c1)
        ys += quadratic_real(-s, c2)
    roots = []
    for y in sorted(ys):
        x = y-shift
        if not roots or abs(x-roots[-1]) > 1e-14*max(abs(x), abs(roots[-1])):
            roots.append(x)
    return roots


def quadratic_complex(b, c):
    D = cmath.sqrt(b*b-4*c)
    root = max([(-b+D)/2, (-b-D)/2], key=abs)
    if root == 0:
        return [0j, 0j]
    return [root, c/root]


def ferrari_complex(a, b, c, d, e):
    if e == 0:
        return [0j] + cardano_complex(a, b, c, d)
    p, q, r, shift = reduced(a, b, c, d, e)
    ys = []
    if q == 0:
        for z in quadratic_complex(p, r):
            ys.extend([cmath.sqrt(z), -cmath.sqrt(z)])
    else:
        ts = cardano_complex(1, -p, -4*r, 4*p*r-q*q)
        t = max(ts, key=lambda x: abs(x-p))
        z = t-p
        denominator = p*p-4*r
        if denominator != 0:
            small_z = q*q/denominator
            if abs(small_z) < 1e-7*max(abs(p), math.sqrt(abs(r))):
                z = small_z
                for i in range(3):
                    z = q*q/(z*z+2*p*z+denominator)
                t = p+z
        s = cmath.sqrt(z)
        c1, c2 = t/2-q/(2*s), t/2+q/(2*s)
        if abs(c1) > abs(c2):
            c2 = r/c1
        elif c2 != 0:
            c1 = r/c2
        ys = quadratic_complex(s, c1)
        ys += quadratic_complex(-s, c2)
    return [y-shift for y in ys]


def galois(coeffs):
    x = sp.Symbol('x')
    poly = sp.Poly.from_list(coeffs, gens=x, domain=sp.QQ)
    print("Полином:", poly.as_expr(), "= 0")
    disc = poly.discriminant()
    print("Дискриминант:", disc)
    if disc == 0:
        print("Полином имеет кратные корни.")
    else:
        print("Полином не имеет кратных корней.")
    print("Разложение:", sp.factor(poly.as_expr()))
    _, factors = poly.factor_list()
    solvable = True
    for factor, power in factors:
        print("Множитель:", factor.as_expr(), "Кратность:", power)
        if factor.degree() <= 4:
            print("Разрешим в радикалах.")
        else:
            group, _ = factor.galois_group()
            print("Группа Галуа:", group)
            print("Разрешимость группы:", group.is_solvable)
            if not group.is_solvable:
                solvable = False
    if solvable:
        print("Уравнение разрешимо в радикалах.")
    else:
        print("Уравнение неразрешимо в радикалах.")
    index = 1
    for factor, power in factors:
        if solvable:
            roots = sp.solve(factor.as_expr(), x)
            if len(roots) != factor.degree() or any(root.has(sp.CRootOf) for root in roots):
                roots = factor.nroots(maxsteps=200)
                print("Численные корни множителя:")
        else:
            roots = factor.nroots(maxsteps=200)
        for root in roots:
            for k in range(power):
                print(f"x{index} = {root}")
                index += 1


def coefficients(n, convert):
    values = []
    for i in range(n, -1, -1):
        while True:
            try:
                value = convert(input(f"a{i} = "))
                if i == n and value == 0:
                    print("Старший коэффициент не может быть нулём.")
                else:
                    values.append(value)
                    break
            except (ValueError, TypeError, ZeroDivisionError):
                print("Введите число.")
    return values


def main():
    while True:
        print("\n1. Кардано (действительные числа)")
        print("2. Феррари (действительные числа)")
        print("3. Кардано (комплексные числа)")
        print("4. Феррари (комплексные числа)")
        print("5. Теория Галуа (вариант 2)")
        print("0. Выход")
        choice = input("Задание: ")
        if choice == "0":
            break
        if choice == "5":
            galois(coefficients(5, sp.Rational))
        elif choice in ("1", "2", "3", "4"):
            degree = 3 if choice in ("1", "3") else 4
            if choice in ("1", "2"):
                coeffs = coefficients(degree, float)
                roots = cardano(*coeffs) if degree == 3 else ferrari(*coeffs)
                print("Количество действительных корней:", len(roots))
                for i, root in enumerate(roots, 1):
                    print(f"x{i} = {root:.10g}")
            else:
                coeffs = coefficients(degree, lambda s: complex(s.replace("i", "j")))
                roots = cardano_complex(*coeffs) if degree == 3 else ferrari_complex(*coeffs)
                for i, root in enumerate(roots, 1):
                    real = root.real
                    imag = root.imag
                    print(f"x{i} = {real:.10g} {imag:+.10g}i")
        else:
            print("Нет такого задания.")


if __name__ == "__main__":
    main()
