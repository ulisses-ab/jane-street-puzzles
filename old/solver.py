import z3


a, b = z3.Reals('a b')   # use Ints(...) if you want integers instead

solver = z3.Solver()
solver.add(6*a - 4*b <= 17)
solver.add(a >= 0)   # you can add as many constraints as you want
solver.add(b >= 0)

if solver.check() == z3.sat:
    model = solver.model()
    print("a =", model[a])
    print("b =", model[b])
else:
    print("No solution")
