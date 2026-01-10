# FDTD 法による電磁界伝播のシミュレーション

## マクスウェル方程式
$$
\nabla \cdot \boldsymbol{D} = \rho
$$

$$
\nabla \cdot \boldsymbol{B} = 0
$$

$$
\nabla \times \boldsymbol{E} + \frac{\partial \boldsymbol{B}}{\partial t} = \boldsymbol{0}
$$

$$
\nabla \times \boldsymbol{H} - \frac{\partial \boldsymbol{D}}{\partial t} = \boldsymbol{j}
$$

## 1次元の場合
真空中の伝播を仮定すると $\boldsymbol{D} = \varepsilon_0 \boldsymbol{E}, \, \boldsymbol{B} = \mu_0 \boldsymbol{H}$ であり、かつ $\rho = 0, \, \boldsymbol{j} = \boldsymbol{0}$ を仮定すると、
$$
\nabla \times \boldsymbol{E} + \mu_0 \frac{\partial \boldsymbol{H}}{\partial t} = \boldsymbol{0}
$$

$$
\nabla \times \boldsymbol{H} - {\varepsilon_0} \frac{\partial \boldsymbol{E}}{\partial t} = \boldsymbol{0}
$$

これを各成分ごとに書き下すと、
$$
\frac{\partial E_x}{\partial t} = \frac{1}{\varepsilon_0} \left(\frac{\partial H_z}{\partial y} - \frac{\partial H_y}{\partial z}\right)
$$

$$
\frac{\partial E_y}{\partial t} = \frac{1}{\varepsilon_0} \left(\frac{\partial H_x}{\partial z} - \frac{\partial H_z}{\partial x}\right)
$$

$$
\frac{\partial E_z}{\partial t} = \frac{1}{\varepsilon_0} \left(\frac{\partial H_y}{\partial x} - \frac{\partial H_x}{\partial y}\right)
$$

$$
\frac{\partial H_x}{\partial t} = \frac{1}{\mu_0} \left(\frac{\partial E_y}{\partial z} - \frac{\partial E_z}{\partial y}\right)
$$

$$
\frac{\partial H_y}{\partial t} = \frac{1}{\mu_0} \left(\frac{\partial E_z}{\partial x} - \frac{\partial E_x}{\partial z}\right)
$$

$$
\frac{\partial H_z}{\partial t} = \frac{1}{\mu_0} \left(\frac{\partial E_x}{\partial y} - \frac{\partial E_y}{\partial x}\right)
$$

$z$ 方向への TEM 波の伝播を考える。

電界が $x$ 成分のみを持つと仮定すると、$\boldsymbol{E} = (E_x(t), 0, 0)$ である。さらに、このとき磁界も $y$ 成分のみとなり、$\boldsymbol{H} = (0, H_y(t), 0)$ である。

このとき、
$$
\frac{\partial E_x}{\partial t} = -\frac{1}{\varepsilon_0}\frac{\partial H_y}{\partial z}
$$

$$
\frac{\partial H_y}{\partial t} = -\frac{1}{\mu_0}\frac{\partial E_x}{\partial z}
$$
