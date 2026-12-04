-- =============================================================
--  实验三：医院诊疗系统 数据库初始化脚本
--  适用：MySQL 8.0 / 8.4   字符集：utf8mb4
--  用法：mysql -u root -p < init.sql
--        或在 Navicat 的查询窗口里整段执行
-- =============================================================

DROP DATABASE IF EXISTS hospital;
CREATE DATABASE hospital DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE hospital;

-- ------------------------------------------------------------
-- 1. 患者表
-- ------------------------------------------------------------
CREATE TABLE Patient (
    ID               varchar(32)  NOT NULL COMMENT '主键 UUID',
    ID_CARD          varchar(20)  NOT NULL COMMENT '身份证号',
    NAME             varchar(50)  NOT NULL COMMENT '姓名',
    SEX              varchar(4)   DEFAULT '男' COMMENT '性别',
    DOB              date         DEFAULT NULL COMMENT '出生日期',
    HEIGHT           decimal(5,1) DEFAULT NULL COMMENT '身高 cm',
    WEIGHT           decimal(5,1) DEFAULT NULL COMMENT '体重 kg',
    MOBILEPHONE      varchar(20)  DEFAULT NULL COMMENT '手机号',
    AGE              int          DEFAULT NULL COMMENT '年龄',
    CREATEDTIMESTAMP datetime     DEFAULT CURRENT_TIMESTAMP COMMENT '建档时间',
    PRIMARY KEY (ID),
    UNIQUE KEY uk_patient_idcard (ID_CARD)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='患者信息';

-- ------------------------------------------------------------
-- 2. 系统用户表
-- ------------------------------------------------------------
CREATE TABLE `User` (
    ID       varchar(32) NOT NULL,
    FULLNAME varchar(50) NOT NULL COMMENT '姓名',
    USERNAME varchar(50) NOT NULL COMMENT '登录名',
    PASSWORD varchar(64) NOT NULL COMMENT '密码',
    PRIMARY KEY (ID),
    UNIQUE KEY uk_user_name (USERNAME)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='系统用户';

-- ------------------------------------------------------------
-- 3. 科室表
-- ------------------------------------------------------------
CREATE TABLE Department (
    ID   varchar(32) NOT NULL,
    NAME varchar(50) NOT NULL COMMENT '科室名称',
    PRIMARY KEY (ID),
    UNIQUE KEY uk_dept_name (NAME)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='科室';

-- ------------------------------------------------------------
-- 4. 医生表
-- ------------------------------------------------------------
CREATE TABLE Doctor (
    ID            varchar(32) NOT NULL,
    EMPLOYEE_NO   varchar(20) NOT NULL COMMENT '工号',
    NAME          varchar(50) NOT NULL COMMENT '姓名',
    DEPARTMENT_ID varchar(32) DEFAULT NULL COMMENT '所属科室',
    PRIMARY KEY (ID),
    UNIQUE KEY uk_doctor_no (EMPLOYEE_NO),
    KEY idx_doctor_dept (DEPARTMENT_ID),
    CONSTRAINT fk_doctor_dept FOREIGN KEY (DEPARTMENT_ID)
        REFERENCES Department (ID) ON UPDATE CASCADE ON DELETE SET NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='医生';

-- ------------------------------------------------------------
-- 5. 操作记录表（选做）
-- ------------------------------------------------------------
CREATE TABLE History (
    ID         varchar(32)  NOT NULL,
    USER_ID    varchar(32)  DEFAULT NULL COMMENT '操作人',
    EVENT      varchar(200) DEFAULT NULL COMMENT '操作内容',
    `TIMESTAMP` datetime    DEFAULT CURRENT_TIMESTAMP COMMENT '发生时间',
    PRIMARY KEY (ID),
    KEY idx_history_time (`TIMESTAMP`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='操作记录';

-- ------------------------------------------------------------
-- 6. 初始数据
-- ------------------------------------------------------------
INSERT INTO `User` (ID, FULLNAME, USERNAME, PASSWORD) VALUES
('u0000000000000000000000000000001', '陈良宇', 'chenly', '123456'),
('u0000000000000000000000000000002', '门诊管理员', 'admin',  'admin');

INSERT INTO Department (ID, NAME) VALUES
('d0000000000000000000000000000001', '内科'),
('d0000000000000000000000000000002', '外科'),
('d0000000000000000000000000000003', '儿科');

INSERT INTO Doctor (ID, EMPLOYEE_NO, NAME, DEPARTMENT_ID) VALUES
('o0000000000000000000000000000001', 'D1001', '李国强', 'd0000000000000000000000000000001'),
('o0000000000000000000000000000002', 'D1002', '王丽',   'd0000000000000000000000000000001'),
('o0000000000000000000000000000003', 'D2001', '张建军', 'd0000000000000000000000000000002'),
('o0000000000000000000000000000004', 'D3001', '刘晓敏', 'd0000000000000000000000000000003');

INSERT INTO Patient (ID, ID_CARD, NAME, SEX, DOB, HEIGHT, WEIGHT, MOBILEPHONE, AGE) VALUES
('p0000000000000000000000000000001', '441900199003120011', '陈志强', '男', '1990-03-12', 175.0, 70.5, '13800138001', 36),
('p0000000000000000000000000000002', '441900198807250022', '林秀芳', '女', '1988-07-25', 162.0, 53.2, '13800138002', 38),
('p0000000000000000000000000000003', '441900200105180033', '黄俊杰', '男', '2001-05-18', 178.5, 68.0, '13800138003', 25),
('p0000000000000000000000000000004', '441900199512090044', '周敏',   '女', '1995-12-09', 165.0, 55.8, '13800138004', 31),
('p0000000000000000000000000000005', '441900197806230055', '吴国强', '男', '1978-06-23', 172.0, 76.4, '13800138005', 48),
('p0000000000000000000000000000006', '441900201003150066', '郑小雨', '女', '2010-03-15', 150.0, 40.2, '13800138006', 16),
('p0000000000000000000000000000007', '441900199209280077', '冯志明', '男', '1992-09-28', 180.0, 82.3, '13800138007', 34),
('p0000000000000000000000000000008', '441900198504110088', '许美玲', '女', '1985-04-11', 158.0, 50.6, '13800138008', 41),
('p0000000000000000000000000000009', '441900199901010099', '何嘉豪', '男', '1999-01-01', 176.0, 66.8, '13800138009', 27),
('p0000000000000000000000000000010', '441900196711200101', '罗玉兰', '女', '1967-11-20', 155.0, 58.0, '13800138010', 59),
('p0000000000000000000000000000011', '441900200307070112', '梁伟健', '男', '2003-07-07', 174.0, 63.5, '13800138011', 23),
('p0000000000000000000000000000012', '441900199404040123', '苏婉婷', '女', '1994-04-04', 160.0, 49.8, '13800138012', 32);

INSERT INTO History (ID, USER_ID, EVENT) VALUES
('h0000000000000000000000000000001', 'u0000000000000000000000000000001', '初始化演示数据');

-- ------------------------------------------------------------
-- 7. 供程序使用的应用账号（避免直接用 root 连接）
-- ------------------------------------------------------------
CREATE USER IF NOT EXISTS 'hospital'@'localhost' IDENTIFIED BY 'hospital123';
GRANT ALL PRIVILEGES ON hospital.* TO 'hospital'@'localhost';
FLUSH PRIVILEGES;

SELECT 'Patient' AS `表`, COUNT(*) AS `记录数` FROM Patient
UNION ALL SELECT 'User', COUNT(*) FROM `User`
UNION ALL SELECT 'Doctor', COUNT(*) FROM Doctor
UNION ALL SELECT 'Department', COUNT(*) FROM Department
UNION ALL SELECT 'History', COUNT(*) FROM History;
