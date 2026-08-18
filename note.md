Forward Kinematics describe where each link is relative to the previous one.

Denavit-Hartenberg Parameters can describe the relationship between two consecutive joint frames using only 4 numbers.

4 Numbers:

Link Length : a

Link Twist : $a$

Link Offset : d

Joint Angle : $\theta$

Transformation Matrix:

    1. rotate about Z by $\theta$

    2. translate along Z by d

    3. translate along X by a

    4. rotate about X by $a$

In a 2-link planar arm, where Link 1 has length $L_1$, and link 2 has length $L_2$,

| Joint	| $\theta$ (variable) | d | a | $a$ | 
| :---  | :--- | :--- | :--- | :--- | 
| 1 | $\theta_1$ | 0 | $L_1$ | 0 | 
| 2 | $\theta_2$ | 0 | $L_2$ | 0 | 
---

FK is simple in this case and given that the end effector coordinate is $(x, y)$, 

$x = L_1\cos\theta_1 + L_2\cos(\theta_1 + \theta_2)$

$y = L_1\sin\theta_1 + L_2\sin(\theta_1 + \theta_2)$
