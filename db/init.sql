CREATE TABLE IF NOT EXISTS patients (
    id BIGSERIAL PRIMARY KEY,
    full_name TEXT NOT NULL,
    phone TEXT NOT NULL UNIQUE,
    email TEXT,
    created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE TABLE IF NOT EXISTS doctors (
    id BIGSERIAL PRIMARY KEY,
    full_name TEXT NOT NULL,
    specialization TEXT NOT NULL,
    room TEXT NOT NULL,
    work_start TIME NOT NULL DEFAULT '09:00',
    work_end TIME NOT NULL DEFAULT '18:00',
    UNIQUE (full_name, specialization)
);

CREATE TABLE IF NOT EXISTS appointments (
    id BIGSERIAL PRIMARY KEY,
    patient_id BIGINT NOT NULL REFERENCES patients(id) ON DELETE CASCADE,
    doctor_id BIGINT NOT NULL REFERENCES doctors(id),
    slot_start TIMESTAMP NOT NULL,
    slot_end TIMESTAMP NOT NULL,
    status TEXT NOT NULL DEFAULT 'booked'
        CHECK (status IN ('booked', 'cancelled', 'completed')),
    created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
    CHECK (slot_end > slot_start)
);

CREATE UNIQUE INDEX IF NOT EXISTS ux_doctor_slot_booked
    ON appointments (doctor_id, slot_start)
    WHERE status = 'booked';

CREATE INDEX IF NOT EXISTS ix_appointments_patient
    ON appointments (patient_id);

CREATE INDEX IF NOT EXISTS ix_appointments_doctor_start
    ON appointments (doctor_id, slot_start);

INSERT INTO doctors (full_name, specialization, room, work_start, work_end)
VALUES
    ('Иванов Иван Иванович', 'Терапевт', '101', '09:00', '18:00'),
    ('Петрова Анна Сергеевна', 'Кардиолог', '202', '09:00', '16:00'),
    ('Сидоров Павел Андреевич', 'Невролог', '305', '10:00', '18:00'),
    ('Кузнецова Мария Викторовна', 'Педиатр', '107', '08:00', '15:00'),
    ('Соколов Дмитрий Олегович', 'Хирург', '210', '09:00', '17:00')
ON CONFLICT (full_name, specialization) DO NOTHING;
