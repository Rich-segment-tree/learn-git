import { describe, it, expect } from "vitest";
import { add, mul } from "./math.js";

describe("math 基础运算", () => {
  it("加法", () => {
    expect(add(1, 2)).toBe(3);
    expect(add(-1, 1)).toBe(0);
  });

  it("乘法", () => {
    expect(mul(3, 4)).toBe(12);
    expect(mul(0, 100)).toBe(0);
  });
});