# Лабораторная работа №2. Объектная модель домена «Деканат»

## Предметная область

**Деканат** — организационное подразделение факультета университета,
которое ведёт учебный процесс, учёт студентов и преподавателей, оформляет
приказы и справки, контролирует успеваемость, сессии, стипендии и
документооборот.

Модель построена на наследовании (люди, документы), включении объектов
(ассоциации) и собственной иерархии исключений. Язык реализации — C++
(единый стиль с `lab1`).

### Итоговая статистика

| Показатель | Требуется | Получено |
|---|---|---|
| Классы (без исключений) | ≥ 50 | **62** |
| Поля | ≥ 150 | **303** |
| Поведения (методы) | ≥ 100 | **303** |
| Ассоциации | ≥ 30 | **96** |
| Классы исключений | ≥ 12 | **15** |

## Сводная таблица классов

Формат строки: `Класс | число полей | число методов | связанные классы`.

| Класс | Поля | Методы | Ассоциации (связанные классы) |
|---|---|---|---|
| Person | 8 | 6 | Address, ContactInfo |
| Address | 6 | 4 | — |
| ContactInfo | 4 | 4 | — |
| Student | 7 | 7 | Person, StudentGroup, PersonalFile |
| BachelorStudent | 4 | 4 | Student, Specialty |
| MasterStudent | 4 | 4 | Student, Teacher |
| PhDStudent | 5 | 5 | Student, Teacher |
| Employee | 6 | 5 | Department |
| Teacher | 6 | 6 | Employee, Subject, Statement |
| Professor | 4 | 4 | Teacher, Department |
| Docent | 4 | 4 | Teacher |
| Assistant | 3 | 3 | Teacher |
| Dean | 5 | 6 | Faculty, Order, Student |
| DeputyDean | 4 | 5 | Dean, Application |
| Secretary | 5 | 5 | DeanOffice, Document |
| Methodist | 5 | 5 | Curriculum, Teacher |
| Curator | 4 | 5 | StudentGroup, Student |
| Faculty | 6 | 6 | Dean, Department, Student |
| Department | 6 | 5 | Teacher, Subject |
| Specialty | 5 | 4 | StudyDirection, StudentGroup, Curriculum |
| StudyDirection | 4 | 4 | Specialty |
| StudentGroup | 6 | 7 | Student, Curator, Specialty |
| Stream | 4 | 4 | StudentGroup, Semester |
| Subject | 6 | 4 | Department, Curriculum, Teacher |
| Curriculum | 6 | 6 | Specialty, AcademicYear, CurriculumItem |
| CurriculumItem | 5 | 4 | Subject, Semester |
| AcademicYear | 4 | 5 | Semester |
| Semester | 5 | 5 | AcademicYear, Exam |
| Classroom | 5 | 4 | Building, Schedule |
| Building | 4 | 3 | Classroom |
| Schedule | 5 | 6 | StudentGroup, Semester, Lesson |
| Lesson | 6 | 4 | Subject, Teacher, Classroom |
| Grade | 5 | 4 | Student, Subject |
| Credit | 4 | 4 | Student, Subject |
| Exam | 5 | 5 | Subject, Classroom, Teacher, Statement |
| Statement | 6 | 6 | Subject, Teacher, StudentGroup, Grade |
| Rating | 4 | 4 | Student, Semester |
| Scholarship | 5 | 5 | Student, ScholarshipType |
| ScholarshipType | 4 | 4 | — |
| Session | 5 | 6 | Semester, Exam |
| Attendance | 4 | 5 | Lesson, AttendanceRecord |
| AttendanceRecord | 4 | 4 | Student |
| AcademicDebt | 4 | 5 | Student, Subject |
| Document | 6 | 5 | Student, Employee |
| Order | 6 | 6 | OrderType, Student, Dean |
| OrderType | 4 | 4 | — |
| Application | 6 | 6 | Student, Employee |
| Certificate | 4 | 5 | Student |
| Transcript | 5 | 5 | Student, Grade |
| Diploma | 6 | 5 | Student |
| PersonalFile | 5 | 6 | Student, Document |
| StudyContract | 6 | 5 | Student |
| Payment | 5 | 5 | StudyContract |
| DeanOffice | 7 | 8 | Faculty, Dean, Student, Order, Document |
| DocumentRegistry | 4 | 5 | Document |
| Archive | 4 | 5 | Document |
| NotificationService | 4 | 4 | Student, Employee |
| Report | 5 | 5 | Employee, DeanOffice |
| ScholarshipCalculator | 3 | 4 | Scholarship, ScholarshipType |
| GPACalculator | 3 | 4 | Grade |
| SessionScheduler | 4 | 5 | Exam, Classroom, Session |
| AdmissionCommittee | 5 | 6 | Application, Student, Dean |
| Exceptions | 1 | 15 | DeanOfficeException, StudentNotFoundException и др. |

## Иерархия наследования

```
Person
├── Student
│   ├── BachelorStudent
│   ├── MasterStudent
│   └── PhDStudent
└── Employee
    ├── Teacher
    │   ├── Professor
    │   ├── Docent
    │   └── Assistant
    ├── Dean
    ├── DeputyDean
    ├── Secretary
    ├── Methodist
    └── Curator

Document
├── Order
├── Application
├── Certificate
├── Transcript
└── Diploma
```

## Детальное описание классов

### Группа 1. Персоналии

**Person** — базовый абстрактный класс человека.
- Поля (8): `firstName`, `lastName`, `middleName`, `birthDate`, `gender`,
  `passportNumber`, `address`, `contactInfo`.
- Методы (6): `getFullName()` — собрать ФИО; `calculateAge()` — вычислить
  возраст; `isAdult()` — проверка совершеннолетия; `validateIdentity()` —
  проверить паспортные данные; `changeName()` — сменить ФИО; `updateContactInfo()` —
  обновить контакты.

**Address** — адрес.
- Поля (6): `country`, `region`, `city`, `street`, `house`, `apartment`.
- Методы (4): `getFormattedAddress()`, `matchesCity()`, `relocate()`, `validate()`.

**ContactInfo** — контактные данные.
- Поля (4): `phone`, `email`, `telegram`, `emergencyPhone`.
- Методы (4): `updatePhone()`, `isValidEmail()`, `sendMessage()`, `notifyEmergencyContact()`.

### Группа 2. Студенты

**Student** — студент (наследник `Person`).
- Поля (7): `studentId`, `recordBookNumber`, `enrollmentDate`, `status`,
  `gpa`, `currentCourse`, `group`.
- Методы (7): `enroll()` — зачислить; `expel()` — отчислить; `transferToGroup()` —
  перевести в другую группу; `calculateGPA()` — посчитать средний балл;
  `hasAcademicDebt()` — проверить задолженности; `requestCertificate()` —
  запросить справку; `changeStatus()` — изменить статус обучения.

**BachelorStudent** — бакалавр.
- Поля (4): `specialty`, `bachelorProgram`, `graduationYear`, `thesisTopic`.
- Методы (4): `chooseSpecialty()`, `defendThesis()`, `applyForMaster()`, `getQualification()`.

**MasterStudent** — магистрант.
- Поля (4): `masterProgram`, `supervisor`, `researchTopic`, `defenseDate`.
- Методы (4): `submitResearch()`, `defendMaster()`, `applyForPhD()`, `chooseSupervisor()`.

**PhDStudent** — аспирант.
- Поля (5): `dissertationTopic`, `supervisor`, `publicationsCount`, `defenseDate`, `scientificDegree`.
- Методы (5): `publishArticle()`, `passCandidateExam()`, `defendDissertation()`, `submitAbstract()`, `getDegree()`.

### Группа 3. Сотрудники

**Employee** — сотрудник (наследник `Person`).
- Поля (6): `employeeId`, `hireDate`, `position`, `salary`, `experience`, `department`.
- Методы (5): `promote()`, `calculateSalary()`, `takeVacation()`, `retire()`, `transferToDepartment()`.

**Teacher** — преподаватель.
- Поля (6): `teacherId`, `academicDegree`, `academicTitle`, `rate`, `weeklyHours`, `subjects`.
- Методы (6): `conductLesson()`, `gradeStudent()`, `createStatement()`,
  `holdConsultation()`, `checkAttendance()`, `assignCourseWork()`.

**Professor** — профессор.
- Поля (4): `scientificSchool`, `publications`, `doctoralStudents`, `lectureHours`.
- Методы (4): `deliverLecture()`, `supervisePhD()`, `publishMonograph()`, `chairDepartment()`.

**Docent** — доцент.
- Поля (4): `teachingLoad`, `methodicalWorks`, `coursesCount`, `category`.
- Методы (4): `deliverSeminar()`, `developMethodology()`, `reviewThesis()`, `conductExam()`.

**Assistant** — ассистент.
- Поля (3): `practiceHours`, `labSkills`, `mentor`.
- Методы (3): `conductPractice()`, `checkLabs()`, `assistProfessor()`.

**Dean** — декан.
- Поля (5): `faculty`, `termStart`, `signature`, `receptionHours`, `deputy`.
- Методы (6): `signOrder()`, `approveCurriculum()`, `expelStudent()`,
  `admitStudent()`, `awardScholarship()`, `holdFacultyMeeting()`.

**DeputyDean** — заместитель декана.
- Поля (4): `responsibilityArea`, `dean`, `delegatedGroups`, `termEnd`.
- Методы (5): `reviewApplication()`, `resolveConflict()`, `controlAttendance()`, `issuePermit()`, `reportToDean()`.

**Secretary** — секретарь деканата.
- Поля (5): `officeNumber`, `workPhone`, `documentsCount`, `archiveAccess`, `receptionSchedule`.
- Методы (5): `registerDocument()`, `issueCertificate()`, `scheduleAppointment()`, `fileDocument()`, `answerCall()`.

**Methodist** — методист.
- Поля (5): `curriculaCount`, `methodicalPlan`, `workload`, `subjects`, `reportPeriod`.
- Методы (5): `developCurriculum()`, `distributeLoad()`, `prepareReport()`, `updatePlan()`, `coordinateTeachers()`.

**Curator** — куратор группы.
- Поля (4): `group`, `studentsCount`, `meetingsHeld`, `contactHours`.
- Методы (5): `holdMeeting()`, `monitorProgress()`, `helpStudent()`, `contactParents()`, `organizeEvent()`.

### Группа 4. Структура факультета

**Faculty** — факультет.
- Поля (6): `facultyId`, `name`, `dean`, `departments`, `specialties`, `studentsCount`.
- Методы (6): `addDepartment()`, `countStudents()`, `findStudent()`, `holdMeeting()`, `assignDean()`, `generateReport()`.

**Department** — кафедра.
- Поля (6): `departmentId`, `name`, `head`, `teachers`, `subjects`, `roomNumber`.
- Методы (5): `addTeacher()`, `assignSubject()`, `countTeachingLoad()`, `holdSession()`, `electHead()`.

**Specialty** — специальность.
- Поля (5): `code`, `name`, `direction`, `groups`, `qualification`.
- Методы (4): `admitStudent()`, `getCurriculum()`, `countGraduates()`, `updateCode()`.

**StudyDirection** — направление подготовки.
- Поля (4): `code`, `name`, `specialties`, `degreeLevel`.
- Методы (4): `addSpecialty()`, `getSpecialties()`, `validateCode()`, `countStudents()`.

**StudentGroup** — учебная группа.
- Поля (6): `groupId`, `name`, `courseNumber`, `curator`, `students`, `specialty`.
- Методы (7): `addStudent()`, `removeStudent()`, `getHeadman()`, `countStudents()`,
  `promoteToNextCourse()`, `expelMember()`, `transferMember()`.

**Stream** — поток.
- Поля (4): `streamId`, `name`, `groups`, `semester`.
- Методы (4): `addGroup()`, `countStudents()`, `scheduleLesson()`, `mergeGroups()`.

### Группа 5. Учебный процесс

**Subject** — дисциплина.
- Поля (6): `subjectId`, `name`, `credits`, `hours`, `controlType`, `department`.
- Методы (4): `changeHours()`, `countHours()`, `assignTeacher()`, `getPrerequisites()`.

**Curriculum** — учебный план.
- Поля (6): `curriculumId`, `specialty`, `academicYear`, `items`, `totalCredits`, `approvalDate`.
- Методы (6): `addItem()`, `removeItem()`, `validate()`, `calculateCredits()`, `approve()`, `findSubject()`.

**CurriculumItem** — строка учебного плана.
- Поля (5): `itemId`, `subject`, `semester`, `hours`, `controlForm`.
- Методы (4): `changeHours()`, `setControlForm()`, `getSubject()`, `validate()`.

**AcademicYear** — учебный год.
- Поля (4): `yearId`, `startDate`, `endDate`, `semesters`.
- Методы (5): `startYear()`, `endYear()`, `getCurrentSemester()`, `countWeeks()`, `addSemester()`.

**Semester** — семестр.
- Поля (5): `semesterId`, `number`, `startDate`, `endDate`, `academicYear`.
- Методы (5): `startSession()`, `endSession()`, `countWeeks()`, `isCurrent()`, `addExam()`.

**Classroom** — аудитория.
- Поля (5): `roomId`, `number`, `building`, `capacity`, `equipment`.
- Методы (4): `reserve()`, `isFree()`, `getSchedule()`, `checkCapacity()`.

**Building** — учебный корпус.
- Поля (4): `buildingId`, `address`, `floors`, `rooms`.
- Методы (3): `addRoom()`, `findRoom()`, `countRooms()`.

**Schedule** — расписание.
- Поля (5): `scheduleId`, `group`, `semester`, `lessons`, `version`.
- Методы (6): `addLesson()`, `removeLesson()`, `findTeacherLoad()`, `detectConflict()`, `publish()`, `getWeekSchedule()`.

**Lesson** — занятие.
- Поля (6): `lessonId`, `subject`, `teacher`, `classroom`, `date`, `timeSlot`.
- Методы (4): `reschedule()`, `cancel()`, `getDuration()`, `checkConflict()`.

### Группа 6. Аттестация и успеваемость

**Grade** — оценка.
- Поля (5): `gradeId`, `student`, `subject`, `value`, `date`.
- Методы (4): `validate()`, `toECTS()`, `isPositive()`, `changeGrade()`.

**Credit** — зачёт.
- Поля (4): `creditId`, `student`, `subject`, `passed`.
- Методы (4): `grant()`, `revoke()`, `isPassed()`, `getExamDate()`.

**Exam** — экзамен.
- Поля (5): `examId`, `subject`, `date`, `classroom`, `examiner`.
- Методы (5): `conduct()`, `gradeStudent()`, `registerAbsence()`, `publishResults()`, `createStatement()`.

**Statement** — экзаменационная ведомость.
- Поля (6): `statementId`, `subject`, `teacher`, `group`, `grades`, `signed`.
- Методы (6): `fill()`, `sign()`, `close()`, `addGrade()`, `calculateAverage()`, `export()`.

**Rating** — рейтинг студента.
- Поля (4): `ratingId`, `student`, `semester`, `value`.
- Методы (4): `recalculate()`, `getRank()`, `isTop()`, `compareWith()`.

**Scholarship** — стипендия.
- Поля (5): `scholarshipId`, `student`, `type`, `amount`, `period`.
- Методы (5): `calculate()`, `award()`, `revoke()`, `increase()`, `isActive()`.

**ScholarshipType** — вид стипендии.
- Поля (4): `typeId`, `name`, `minGPA`, `amount`.
- Методы (4): `checkEligibility()`, `getAmount()`, `updateRate()`, `compare()`.

**Session** — экзаменационная сессия.
- Поля (5): `sessionId`, `semester`, `exams`, `startDate`, `endDate`.
- Методы (6): `open()`, `close()`, `addExam()`, `getSchedule()`, `countDebts()`, `extend()`.

**Attendance** — посещаемость занятия.
- Поля (4): `attendanceId`, `lesson`, `records`, `date`.
- Методы (5): `markPresent()`, `markAbsent()`, `calculatePercent()`, `getAbsenteeList()`, `correct()`.

**AttendanceRecord** — запись о посещаемости.
- Поля (4): `recordId`, `student`, `status`, `comment`.
- Методы (4): `setStatus()`, `isAbsent()`, `justify()`, `getReason()`.

**AcademicDebt** — академическая задолженность.
- Поля (4): `debtId`, `student`, `subject`, `deadline`.
- Методы (5): `register()`, `close()`, `extendDeadline()`, `isOverdue()`, `notifyStudent()`.

### Группа 7. Документы

**Document** — базовый документ.
- Поля (6): `documentId`, `number`, `type`, `creationDate`, `author`, `status`.
- Методы (5): `sign()`, `archive()`, `validate()`, `getSummary()`, `copy()`.

**Order** — приказ.
- Поля (6): `orderId`, `orderType`, `number`, `date`, `students`, `content`.
- Методы (6): `execute()`, `cancel()`, `publish()`, `addStudent()`, `sign()`, `getType()`.

**OrderType** — вид приказа.
- Поля (4): `typeId`, `name`, `template`, `requiresDeanSignature`.
- Методы (4): `apply()`, `getTemplate()`, `validate()`, `describe()`.

**Application** — заявление студента.
- Поля (6): `applicationId`, `student`, `type`, `text`, `status`, `submissionDate`.
- Методы (6): `submit()`, `approve()`, `reject()`, `withdraw()`, `assignReviewer()`, `getStatus()`.

**Certificate** — справка.
- Поля (4): `certificateId`, `student`, `purpose`, `issueDate`.
- Методы (5): `issue()`, `print()`, `sign()`, `cancel()`, `getValidity()`.

**Transcript** — выписка об успеваемости.
- Поля (5): `transcriptId`, `student`, `grades`, `averageMark`, `issueDate`.
- Методы (5): `generate()`, `addGrade()`, `calculateAverage()`, `sign()`, `export()`.

**Diploma** — диплом.
- Поля (6): `diplomaId`, `student`, `qualification`, `thesisTitle`, `issueDate`, `honors`.
- Методы (5): `issue()`, `register()`, `verify()`, `getSupplement()`, `annul()`.

**PersonalFile** — личное дело студента.
- Поля (5): `fileId`, `student`, `documents`, `createdDate`, `status`.
- Методы (6): `addDocument()`, `findDocument()`, `close()`, `reopen()`, `getFullHistory()`, `archiveFile()`.

**StudyContract** — договор об обучении.
- Поля (6): `contractId`, `student`, `amount`, `startDate`, `endDate`, `paid`.
- Методы (5): `sign()`, `registerPayment()`, `calculateDebt()`, `terminate()`, `renew()`.

**Payment** — оплата обучения.
- Поля (5): `paymentId`, `contract`, `amount`, `date`, `method`.
- Методы (5): `process()`, `refund()`, `validate()`, `getReceipt()`, `split()`.

### Группа 8. Системы и сервисы

**DeanOffice** — собственно деканат (главный агрегат).
- Поля (7): `officeId`, `faculty`, `dean`, `employees`, `documents`, `studentsCount`, `academicYear`.
- Методы (8): `admitStudent()`, `expelStudent()`, `findStudent()`, `registerOrder()`,
  `issueCertificate()`, `assignGroup()`, `generateReport()`, `transferStudent()`.

**DocumentRegistry** — реестр документов.
- Поля (4): `registryId`, `documents`, `lastNumber`, `year`.
- Методы (5): `register()`, `find()`, `count()`, `getNextNumber()`, `archiveOld()`.

**Archive** — архив.
- Поля (4): `archiveId`, `files`, `capacity`, `currentSize`.
- Методы (5): `store()`, `retrieve()`, `search()`, `purgeOld()`, `countDocuments()`.

**NotificationService** — служба уведомлений.
- Поля (4): `serviceId`, `queue`, `sentCount`, `channel`.
- Методы (4): `sendEmail()`, `sendSMS()`, `notifyGroup()`, `clearQueue()`.

**Report** — отчёт.
- Поля (5): `reportId`, `type`, `period`, `data`, `author`.
- Методы (5): `generate()`, `export()`, `print()`, `sign()`, `summarize()`.

**ScholarshipCalculator** — расчёт стипендий.
- Поля (3): `rules`, `minGPA`, `budget`.
- Методы (4): `calculate()`, `checkEligibility()`, `distribute()`, `getRemainingFunds()`.

**GPACalculator** — расчёт среднего балла.
- Поля (3): `grades`, `scale`, `weights`.
- Методы (4): `calculate()`, `toECTS()`, `getScholarshipGPA()`, `reset()`.

**SessionScheduler** — планировщик сессии.
- Поля (4): `exams`, `classrooms`, `session`, `conflicts`.
- Методы (5): `schedule()`, `detectConflict()`, `reschedule()`, `publish()`, `optimize()`.

**AdmissionCommittee** — приёмная комиссия.
- Поля (5): `committeeId`, `applicants`, `plan`, `chairman`, `results`.
- Методы (6): `acceptApplication()`, `conductExam()`, `calculateScore()`, `enroll()`, `reject()`, `publishList()`.

## Собственные исключения (15)

| Исключение | Когда возникает |
|---|---|
| `DeanOfficeException` | базовый класс всех исключений домена |
| `StudentNotFoundException` | студент не найден в базе деканата |
| `InvalidStudentDataException` | некорректные данные студента |
| `DuplicateStudentException` | попытка повторно зачислить студента |
| `GroupOverflowException` | превышена вместимость учебной группы |
| `InvalidGradeException` | оценка вне допустимого диапазона |
| `GradeAlreadyExistsException` | оценка по дисциплине уже выставлена |
| `CurriculumMismatchException` | дисциплина не соответствует учебному плану |
| `ScholarshipNotAvailableException` | студент не имеет права на стипендию |
| `InvalidApplicationException` | некорректное или неполное заявление |
| `OrderNotFoundException` | приказ не найден в реестре |
| `AcademicDebtException` | наличие академической задолженности |
| `InvalidPaymentException` | ошибка при оплате обучения |
| `PrerequisiteNotMetException` | не выполнены предпосылки дисциплины |
| `ScheduleConflictException` | конфликт расписания (преподаватель/аудитория/группа) |

## Ассоциации (96)

- `Person` → `Address`, `ContactInfo`
- `Student` → `Person`, `StudentGroup`, `PersonalFile`
- `BachelorStudent` → `Student`, `Specialty`
- `MasterStudent` → `Student`, `Teacher`
- `PhDStudent` → `Student`, `Teacher`
- `Employee` → `Person`, `Department`
- `Teacher` → `Employee`, `Subject`, `Statement`
- `Professor` → `Teacher`, `Department`
- `Docent` → `Teacher`
- `Assistant` → `Teacher`
- `Dean` → `Faculty`, `Order`, `Student`
- `DeputyDean` → `Dean`, `Application`
- `Secretary` → `DeanOffice`, `Document`
- `Methodist` → `Curriculum`, `Teacher`
- `Curator` → `StudentGroup`, `Student`
- `Faculty` → `Dean`, `Department`, `Student`
- `Department` → `Teacher`, `Subject`
- `Specialty` → `StudyDirection`, `StudentGroup`, `Curriculum`
- `StudyDirection` → `Specialty`
- `StudentGroup` → `Student`, `Curator`, `Specialty`
- `Stream` → `StudentGroup`, `Semester`
- `Subject` → `Department`, `Curriculum`, `Teacher`
- `Curriculum` → `Specialty`, `AcademicYear`, `CurriculumItem`
- `CurriculumItem` → `Subject`, `Semester`
- `AcademicYear` → `Semester`
- `Semester` → `AcademicYear`, `Exam`
- `Classroom` → `Building`, `Schedule`
- `Building` → `Classroom`
- `Schedule` → `StudentGroup`, `Semester`, `Lesson`
- `Lesson` → `Subject`, `Teacher`, `Classroom`
- `Grade` → `Student`, `Subject`
- `Credit` → `Student`, `Subject`
- `Exam` → `Subject`, `Classroom`, `Teacher`, `Statement`
- `Statement` → `Subject`, `Teacher`, `StudentGroup`, `Grade`
- `Rating` → `Student`, `Semester`
- `Scholarship` → `Student`, `ScholarshipType`
- `Session` → `Semester`, `Exam`
- `Attendance` → `Lesson`, `AttendanceRecord`
- `AttendanceRecord` → `Student`
- `AcademicDebt` → `Student`, `Subject`
- `Document` → `Student`, `Employee`
- `Order` → `OrderType`, `Student`, `Dean`
- `Application` → `Student`, `Employee`
- `Certificate` → `Student`
- `Transcript` → `Student`, `Grade`
- `Diploma` → `Student`
- `PersonalFile` → `Student`, `Document`
- `StudyContract` → `Student`
- `Payment` → `StudyContract`
- `DeanOffice` → `Faculty`, `Dean`, `Student`, `Order`, `Document`
- `DocumentRegistry` → `Document`
- `Archive` → `Document`
- `NotificationService` → `Student`, `Employee`
- `Report` → `Employee`, `DeanOffice`
- `ScholarshipCalculator` → `Scholarship`, `ScholarshipType`
- `GPACalculator` → `Grade`
- `SessionScheduler` → `Exam`, `Classroom`, `Session`
- `AdmissionCommittee` → `Application`, `Student`, `Dean`

## Соответствие требованиям

| Требование | Минимум | Факт |
|---|---|---|
| Классов | 50 | 62 (+15 исключений) |
| Полей | 150 | 303 |
| Уникальных поведений | 100 | 303 |
| Ассоциаций | 30 | 96 |
| Собственных исключений | 12 | 15 |

## Структура исходного кода (C++)

```
lab2/
├── CMakeLists.txt              # сборка библиотеки DeanOffice и демо cli
├── main.cpp                    # небольшой демонстрационный сценарий
├── README.MD
├── include/deanoffice/
│   ├── common/types.h          # Id, Date и перечисления (Gender, StudentStatus, …)
│   ├── exceptions.h            # 15 собственных исключений
│   ├── deanoffice.h            # агрегирующий заголовок (включает все классы)
│   └── <класс>.h               # по одному заголовку на каждый из 62 классов
└── src/
    └── <класс>.cpp             # заглушки методов (return {} / пустое тело)
```

Каждый заголовок использует include guard (`DEANOFFICE_<КЛАСС>_H`),
пространство имён `deanoffice` и содержит объявление методов (`public`)
и полей (`private`). Наследование реализовано через `public`-наследование
(см. схему выше), ассоциации — через указатели и `std::vector<>`,
необходимые типы подключаются через forward-объявления.

### Сборка и запуск

```bash
cd lab2
cmake -S . -B build
cmake --build build -j
./build/cli
```

Требования: CMake ≥ 3.10 и компилятор с поддержкой C++17.

### Отличия имён полей от README

Из-за зарезервированных слов и конфликтов имён базового класса:

| README | Код | Причина |
|---|---|---|
| `OrderType.template` | `templateText` | `template` — ключевое слово C++ |
| `Statement.signed` | `signedFlag` | `signed` — ключевое слово C++ |
